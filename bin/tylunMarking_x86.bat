::@setlocal enabledelayedexpansion
@set WorkDir=%~dp0
@cd /d %WorkDir%\..\lib\x86
@set libx86=%cd%
@set libopencv=%libx86%\opencv-2.4.11
@set libqt=%libx86%\qt-4.8.5
@cd /d %WorkDir%
@set PATH=%libqt%\bin;%libx86%;%libqt%\lib;%libqt%\plugins;%libopencv%
@tylunMarking_x86.exe 1751215723