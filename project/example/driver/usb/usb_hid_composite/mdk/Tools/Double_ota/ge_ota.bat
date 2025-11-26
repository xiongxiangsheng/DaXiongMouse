@echo off
set Download_bin=.\Output\Download.bin
set Ota_use_bin=.\Output\ota_data.bin

REM  set Host_bin=.\output_tool\host
set Host_addr=0x11002000

set App_bin=.\Output\0_ram.bin
set Loading_addr=0x11012000
REM Back area
set Back_addr=0x20000

set soft_ver=0x10
set hard_ver=0x20

set Is_xip_mode=1
REM If If_add_app is set to 1, then Download_bin = Host_bin + App_bin; else Download_bin = Host_bin. 
set Is_add_app=1

REM Set boot2 start app,Only 1 can set 1.
set RUN1=1
set RUN2=0

.\Tools\Double_ota\ge.exe %App_bin% ^
%soft_ver%          %hard_ver% ^
%Back_addr%                    ^
%Loading_addr%                 ^
%Is_xip_mode%                  ^
%Ota_use_bin%

.\Tools\Double_ota\xinchip_bootloader2_tool.exe  .\Tools\Double_ota\boot2  ^
%App_bin%     %Host_addr%  %RUN1%  ^
%App_bin%     %Loading_addr%  %RUN2%  ^
%Download_bin% %Is_add_app%

copy %Download_bin% .\
exit



