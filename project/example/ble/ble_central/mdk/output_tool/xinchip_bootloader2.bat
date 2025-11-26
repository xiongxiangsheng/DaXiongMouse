cd ./output_tool
copy ..\app.bin .\
xinchip_bootloader2_tool.exe  boot2  ^
stack.bin  0x11002000  0 ^
app.bin            0x11014000  1  ^
ble_Central.bin 1
del  ..\app.bin
copy .\ble_Central.bin ..\