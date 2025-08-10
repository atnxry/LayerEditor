::@setlocal enabledelayedexpansion
@set WorkDir=%~dp0
@cd /d %WorkDir%\..\lib\x64
@set libx64=%cd%
@set libopencv=%libx64%\opencv
@set libqt=%libx64%\qt-4.8.6
@cd /d %WorkDir%
@set PATH=%libqt%\bin;%libx64%;%libqt%\lib;%libqt%\plugins;%libopencv%
@tylunMarking_x64.exe 1751215723