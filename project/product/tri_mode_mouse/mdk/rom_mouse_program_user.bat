@echo off
cd ..\..\..\..\
set UV=C:\Keil_v5\UV4\UV4.exe
::查找uvprojx工程文件
for /f "usebackq delims=" %%j in (`dir /s /b %cd%\boot2.uvprojx`) do (
if exist %%j (
set UV_PRO_PATH="%%j"))
echo ---------------------------------------------------------------
echo %UV_PRO_PATH%
echo Init building ...
echo >build_log.txt
%UV% -j0 -sg -b %UV_PRO_PATH% -o %cd%\build_log.txt
type build_log.txt

REM ::查找uvprojx工程文件
REM for /f "usebackq delims=" %%j in (`dir /s /b %cd%\rom_stack.uvprojx`) do (
REM if exist %%j (
REM set UV_PRO_PATH="%%j"))
REM echo ---------------------------------------------------------------
REM echo %UV_PRO_PATH%
REM echo Init building ...
REM echo >build_log.txt
REM %UV% -j0 -sg -b %UV_PRO_PATH% -o %cd%\build_log.txt
REM type build_log.txt
python .\project\example\ble\ble_peripheral_lib\mdk\rom_auto_complie_host.py

::查找uvprojx工程文件
for /f "usebackq delims=" %%j in (`dir /s /b %cd%\ble_mouse.uvprojx`) do (
if exist %%j (
set UV_PRO_PATH="%%j"))
echo ---------------------------------------------------------------
echo %UV_PRO_PATH%
echo Init building ...
echo >build_log.txt
%UV% -j0 -sg -b %UV_PRO_PATH% -o %cd%\build_log.txt
type build_log.txt


:: 替换符合表
python .\project\product\tri_mode_mouse\mdk\rom_auto_complie.py

@REM copy .\project\product\ble_peripheral_lib\mdk\Objects\Xinc_ble_sdk.lib  .\project\product\tri_mode_mouse\app\src\Xinc_ble_sdk.lib

copy .\component\boot2\mdk\boot2 .\Project\product\tri_mode_mouse\output_bin\boot2
copy .\component\boot2\mdk\boot2 .\Project\product\tri_mode_mouse\mdk\output_tool\boot2

@REM ::查找uvprojx工程文件
@REM for /f "usebackq delims=" %%j in (`dir /s /b %cd%\tri_mode_mouse.uvprojx`) do (
@REM if exist %%j (
@REM set UV_PRO_PATH="%%j"))
@REM echo ---------------------------------------------------------------
@REM echo %UV_PRO_PATH%
@REM echo Init building ...
@REM echo >build_log.txt
@REM %UV% -j0 -sg -b %UV_PRO_PATH% -o %cd%\build_log.txt
@REM type build_log.txt



::copy .\Project\example\ble\rom_stack\mdk\stack_d7c6fc5c_2023_11_22.bin  .\Project\product\tri_mode_mouse\output_bin\stack.bin
copy .\project\example\ble\ble_peripheral_lib\mdk\host.bin  .\Project\product\tri_mode_mouse\output_bin\host.bin
copy .\project\example\ble\ble_peripheral_lib\mdk\host.bin  .\Project\product\tri_mode_mouse\mdk\output_tool\host
copy .\Project\product\tri_mode_mouse\mdk\app.bin .\Project\product\tri_mode_mouse\output_bin\app.bin 


copy .\component\ble\ip\ble\ll\api\rwble_config.h           ..\three_mouse\component\ble\ip\ble\ll\api\rwble_config.h
copy .\component\ble\modules\rwip\api\rwip_config.h         ..\three_mouse\component\ble\modules\rwip\api\rwip_config.h
copy .\project\product\tri_mode_mouse\app\src\rom_symdefs.o   ..\three_mouse\project\leaves\source_code\device\app\src\rom_symdefs.o
copy .\project\example\ble\ble_peripheral_lib\mdk\host.bin  ..\three_mouse\project\leaves\source_code\device\mdk\output_tool\host


@REM .\Project\product\tri_mode_mouse\output_bin\xinchip_bootloader2_tool.exe  .\Project\product\tri_mode_mouse\output_bin\boot2  ^
@REM .\Project\product\tri_mode_mouse\output_bin\host.bin  0x11002000  0 ^
@REM .\Project\product\tri_mode_mouse\output_bin\app.bin            0x11013000  1  ^
@REM .\Project\product\tri_mode_mouse\output_bin\tri_mode_mouse.bin 1

cd .\project\product\tri_mode_mouse\mdk

pause