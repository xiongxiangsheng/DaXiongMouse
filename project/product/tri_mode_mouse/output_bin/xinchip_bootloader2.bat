cd ./output_bin
copy ..\app.bin .\

xinchip_bootloader2_tool.exe  boot2  ^
stack.bin  0x11003000  1 ^
app.bin     0x11013000  0  ^
ble_peripheral.bin 1

copy .\ble_peripheral.bin ..\
