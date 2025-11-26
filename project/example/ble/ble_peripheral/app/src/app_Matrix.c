#include "app_matrix.h"
#include "app_keycode.h"
#include "app_sys_config.h"





void init_matrix_gpio(matrix_t* matrix)
{
    uint8_t i;

    for(i = 0; i < matrix->row_qty; ++i)
    {
        xc_gpio_direction_config(matrix->row_table[i], GPIO_DIR_INPUT);
		    xc_gpio_pull_config(matrix->row_table[i],GPIO_PULLDOWN);
    }

    for(i = 0; i < matrix->col_qty; ++i)
    {
        xc_gpio_direction_config(matrix->col_table[i], GPIO_DIR_INPUT);
		    xc_gpio_pull_config(matrix->col_table[i],GPIO_PULLDOWN);
    }
}


//row扫
//1、配置 row 输入下拉
//2、配置 col 推挽 高电平
//3、读row ,高电平，按下
void init_scan_row(matrix_t* matrix)  //200us ~  350us(ble intrrupt)
{
    uint8_t i;

    for(i = 0; i < matrix->row_qty; ++i)
    {
        xc_gpio_direction_config(matrix->row_table[i], GPIO_DIR_INPUT);
		    xc_gpio_pull_config(matrix->row_table[i],GPIO_PULLDOWN);
    }
    for(i = 0; i < matrix->col_qty; ++i)
    {
        xc_gpio_direction_config(matrix->col_table[i],GPIO_DIR_OUTPUT);
		    xc_gpio_write_pin(matrix->col_table[i],GPIO_PIN_SET);
    }
}

//col扫
//1、配置 col 输入下拉
//2、配置 row 推挽 高电平
//3、读col ,高电平，按下
void init_scan_col(matrix_t* matrix)
{
    uint8_t i;

    for(i = 0; i < matrix->col_qty; ++i)
    {
        xc_gpio_direction_config(matrix->col_table[i], GPIO_DIR_INPUT);
		    xc_gpio_pull_config(matrix->col_table[i],GPIO_PULLDOWN);
    }
    for(i = 0; i < matrix->row_qty; ++i)
    {
        xc_gpio_direction_config(matrix->row_table[i],GPIO_DIR_OUTPUT);
	    	xc_gpio_write_pin(matrix->row_table[i],GPIO_PIN_SET);
    }
}



char scan_row(matrix_t* matrix)  //37us
{
    uint8_t i,press=0;
    for(i = 0; i < matrix->row_qty; ++i)
    {
        if(xc_gpio_read_pin(matrix->row_table[i]))
        {
            matrix->pos[0][matrix->col_qty] |= 1 << i;
            press = 1;
            //printf("r= 0x%x\n",i);
        }
    }
    return press;
}



void scan_col(matrix_t* matrix)
{
    uint8_t i;

    for(i = 0; i < matrix->col_qty; ++i)
    {
        if(xc_gpio_read_pin(matrix->col_table[i]))
        {
            matrix->pos[0][i] |= 1 << matrix->row_qty;
            //printf("c= 0x%x\n",i);
        }
    }
}




char matrix_scan_key(matrix_t* matrix)
{
	uint8_t key_sta = 0;
    uint8_t i, j;
    uint8_t(*p)[matrix->row_qty] = NULL;

    p = (uint8_t(*)[matrix->row_qty])matrix->map;

    /*初始化所有GPIO*/
    ///init_matrix_gpio(matrix);
    /*扫描ROW*/
    init_scan_row(matrix);
    if(scan_row(matrix) == 0) return 0;


    /*扫描COL*/
    init_scan_col(matrix);
    scan_col(matrix);

    /*键位置位*/
    for(i = 0; i < matrix->col_qty; ++i)
    {
        for(j = 0; j < matrix->row_qty; ++j)
        {
			//printf("p[%d][%d] = 0x%x\n",i,j,p[i][j]);
            if( matrix->pos[0][matrix->col_qty] & (1 << j) &&
                    matrix->pos[0][i] & (1 << matrix->row_qty) &&
                    p[i][j] != 0x00)
            {
                matrix->pos[0][i] |= 1 << j;
								key_sta = 1;
				//printf("c 0x%x  r: 0x%x\n",i,j);
            }
        }
    }

    return key_sta;
}




void matrix_scan_again(matrix_t* matrix)
{
    uint8_t i, j;

    ///init_matrix_gpio(matrix);
    for(i = 0; i < matrix->col_qty; ++i)
    {
        for(j = 0; j < matrix->row_qty && matrix->pos[i] != 0x00; ++j)
        {
            if(matrix->pos[0][i] & 1 << j)
            {
								xc_gpio_direction_config(matrix->col_table[i],GPIO_DIR_OUTPUT);
								xc_gpio_write_pin(matrix->col_table[i],GPIO_PIN_SET);
							
                if(!xc_gpio_read_pin(matrix->row_table[j]))
                {
                    matrix->pos[0][i] &= ~(1 << j);
                    //printf("pos = 0x%x\n",matrix->pos[0][i]);
                }

                xc_gpio_direction_config(matrix->col_table[i], GPIO_DIR_INPUT);
								xc_gpio_pull_config(matrix->col_table[i],GPIO_PULLDOWN);
            }
        }
    }
}






static void is_ghost(matrix_t* matrix)
{
    uint8_t i, j, x, y;
    uint8_t rc = 0x00, cc = 0x00;
    uint8_t(*p)[matrix->row_qty] = NULL;

    p = (uint8_t(*)[matrix->row_qty])matrix->map;



    for(i = 0; i < matrix->col_qty; ++i)
    {
        for(j = 0; j < matrix->row_qty && matrix->pos[1][i] != 0x00; ++j)
        {
            if( matrix->pos[1][i] & 1 << j )
            {

                /*统计键位所在的C,R线按下键数量*/
                for(x = 0; x < matrix->col_qty; ++x)
                {
                    if( matrix->pos[0][x] & 1 << j )
                    {
                        rc++;
                    }
                }
                for(y = 0; y < matrix->row_qty; ++y)
                {
                    if( matrix->pos[0][i] & 1 << y )
                    {
                        cc++;
                    }
                }

                /*是不是鬼键*/
                if(!(rc >= 2 && cc >= 2))
                {


                    key_down(Buff_data, p[i][j]);
                }
                else
                {
                    matrix->ghost = 0x01;
                }
            }
            rc = 0;
            cc = 0;
        }
    }
}



void matrix_key_handle(matrix_t* matrix)
{
    uint8_t r, c;
    //uint8_t(*p)[matrix->row_qty] = NULL;

    //p = (uint8_t(*)[matrix->row_qty])matrix->map;
    key_clear(Buff_data);

    for(c = 0; c < matrix->col_qty; ++c)
    {
        for(r = 0; r < matrix->row_qty && matrix->pos[0][c] != 0x00; ++r)
        {
            if( matrix->pos[0][c] & 1 << r )
            {
                matrix->pos[1][c] |= 1 << r;
            }
        }
    }

    is_ghost(matrix);

    memset(matrix->pos, 0x00, sizeof(matrix->pos));
}







