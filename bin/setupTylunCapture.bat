@rem z7指向本地安装的7z绝对文件路径
@set z7="C:\Program Files\7-Zip\7z.exe"
@set WORKDIR=%~dp0
@set VERSION="-v1.1.2"
@cd /d %WORKDIR%
@if exist tylunCapture%VERSION% (
  @rmdir /q /s tylunCapture%VERSION%
)

@if exist tylunCapture%VERSION%.zip (
  @del /q /s tylunCapture%VERSION%.zip
)

@mkdir tylunCapture%VERSION%
@cd /d tylunCapture%VERSION%
@mkdir bin
@copy /y ..\tylunCapture*.bat bin\
@copy /y ..\tylunCapture*.exe bin\
@xcopy /e /y /f ..\..\lib lib\
@xcopy /e /y /f ..\..\icon icon\
@xcopy /e /y /f ..\..\conf conf\

@%z7% a tylunCapture%VERSION%.zip *
@move /y tylunCapture%VERSION%.zip ..
@cd /d ..
@del /q /s tylunCapture%VERSION%
@rmdir /q /s tylunCapture%VERSION%

@echo.
@echo.
@echo -------------------------------- finish success --------------------------------
@pause