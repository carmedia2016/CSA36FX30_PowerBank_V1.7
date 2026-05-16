@echo off
::删除Objects目录下所有编译生成的文件,节省网盘空间
del /q .\PROJECT\OBJ\*.crf
del /q .\PROJECT\OBJ\*.o
del /q .\PROJECT\OBJ\*.d
del /q .\PROJECT\OBJ\*.lnp
del /q .\PROJECT\OBJ\*.DEP