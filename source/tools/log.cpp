/*************************************************************************
*Copyright (C), 2023-2030, tanhuang
**************************************************************************
*@文件名称:
*   tools_pub.cpp
*@文件描述:
*   基础库相关函数接口实现源文件
*@版本信息:
*   v0.1
*@修改历史:
*   1).created by tanhuang, 2023/8/1
*************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <io.h>
#include <cstring>
#include <windows.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "defines.h"
#include "log.h"

#define MAX_LOG_SIZE    (1048576 * 100)
#define LOG_DEBUG

static char buffer[2048];
static CRITICAL_SECTION lock;

static unsigned int level = LE_DEBUG | LE_SYS | LE_WARN | LE_ERROR;
static unsigned char initflag = 0;
static char logfile[MAX_PATH];
static char logfile_bak[MAX_PATH];

int log_Init(const char* file)
{
    int offset = 0;
    
    if (initflag)return 0;
    
    InitializeCriticalSection(&lock);
    
    TYLUN_MEMSET(logfile, 0, TYLUN_DIM(logfile));
    TYLUN_MEMSET(logfile_bak, 0, TYLUN_DIM(logfile_bak));
    TYLUN_MEMCPY(logfile, file, strlen(file) + 1);
    offset = _snprintf(logfile_bak, TYLUN_DIM(logfile_bak), "%s.1", logfile);
    if (offset <= 0 ||offset == TYLUN_DIM(logfile_bak))
    {
        return -5;
    }

    initflag = 1;
    return 0;
}

void log_MsgTrace(const char* format, ...)
{
    if (!initflag || LE_TRACE != (level & LE_TRACE))
    {
        return;
    }
    
	int len = 0;
    int offset = 0;
	char* buffer = (char*)malloc(2048);
	SYSTEMTIME curTimeStamp;
	FILE* fp = NULL;
    DWORD taskId = GetCurrentThreadId();

	if (!buffer)
	{
		return;
	}

	memset(buffer, 0, 2048);

	GetLocalTime(&curTimeStamp);
	offset = _snprintf(buffer, 2046, "[%04d-%02d-%02d %02d:%02d:%02d][TRACE][%ld]:",
		curTimeStamp.wYear, curTimeStamp.wMonth, curTimeStamp.wDay,
		curTimeStamp.wHour, curTimeStamp.wMinute, curTimeStamp.wSecond, taskId);
	if (offset <= 0 || 2046 == offset)
	{
		free(buffer);
		return;
	}

	len += offset;

	va_list marker;
    va_start(marker, format);

	offset = vsprintf(buffer + offset, format, marker);
    //offset = _snprintf(buffer + offset, 2046 - len, format, marker);
	//if (offset <= 0 || 2046 - len == offset)
	if (offset <= 0)
	{
		free(buffer);
		return;
	}

    va_end(marker);

	len += offset;
    buffer[len] = '\n';
    buffer[len + 1] = '\0';

	EnterCriticalSection(&lock);

    struct _stat st;
    TYLUN_MEMSET(&st, 0, sizeof(struct _stat));
    if (!_stat(logfile, &st))
    {
        if (st.st_size > MAX_LOG_SIZE)
        {
            _unlink(logfile);
        }
    }
    
	fp = fopen(logfile, "a+");
	if (!fp)
	{
		goto back;
	}

	(void)fwrite(buffer, len + 1, 1, fp);
	fclose(fp);

#ifdef LOG_DEBUG
    printf("%s", buffer);
#endif

back:
	LeaveCriticalSection(&lock);
	free(buffer);

	return;
}

void log_MsgDebug(const char* format, ...)
{
    if (!initflag || LE_DEBUG != (level & LE_DEBUG))
    {
        return;
    }
    
	int len = 0;
    int offset = 0;
	char* buffer = (char*)malloc(2048);
	SYSTEMTIME curTimeStamp;
	FILE* fp = NULL;
    DWORD taskId = GetCurrentThreadId();
    
	if (!buffer)
	{
		return;
	}

	memset(buffer, 0, 2048);

	GetLocalTime(&curTimeStamp);
	offset = _snprintf(buffer, 2046, "[%04d-%02d-%02d %02d:%02d:%02d][DEBUG][%ld]:",
		curTimeStamp.wYear, curTimeStamp.wMonth, curTimeStamp.wDay,
		curTimeStamp.wHour, curTimeStamp.wMinute, curTimeStamp.wSecond, taskId);
	if (offset <= 0 || 2046 == offset)
	{
		free(buffer);
		return;
	}

	len += offset;

	va_list marker;
    va_start(marker, format);

	offset = vsprintf(buffer + offset, format, marker);
    //offset = _snprintf(buffer + offset, 2046 - len, format, marker);
	//if (offset <= 0 || 2046 - len == offset)
	if (offset <= 0)
	{
		free(buffer);
		return;
	}

    va_end(marker);

	len += offset;
    buffer[len] = '\n';
    buffer[len + 1] = '\0';

	EnterCriticalSection(&lock);
    struct _stat st;
    TYLUN_MEMSET(&st, 0, sizeof(struct _stat));
    if (!_stat(logfile, &st))
    {
        if (st.st_size > MAX_LOG_SIZE)
        {
            _unlink(logfile_bak);
            (void)rename(logfile, logfile_bak);
        }
    }
    
	fp = fopen(logfile, "a+");
	if (!fp)
	{
		goto back;
	}

	(void)fwrite(buffer, len + 1, 1, fp);
	fclose(fp);

#ifdef LOG_DEBUG
    printf("%s", buffer);
#endif

back:
	LeaveCriticalSection(&lock);
	free(buffer);

	return;
}

void log_MsgInfo(const char* format, ...)
{
    if (!initflag || LE_INFO != (level & LE_INFO))
    {
        return;
    }
    
	int len = 0;
    int offset = 0;
	char* buffer = (char*)malloc(2048);
	SYSTEMTIME curTimeStamp;
	FILE* fp = NULL;
    DWORD taskId = GetCurrentThreadId();

	if (!buffer)
	{
		return;
	}

	memset(buffer, 0, 2048);

	GetLocalTime(&curTimeStamp);
	offset = _snprintf(buffer, 2046, "[%04d-%02d-%02d %02d:%02d:%02d][INFO][%ld]:",
		curTimeStamp.wYear, curTimeStamp.wMonth, curTimeStamp.wDay,
		curTimeStamp.wHour, curTimeStamp.wMinute, curTimeStamp.wSecond, taskId);
	if (offset <= 0 || 2046 == offset)
	{
		free(buffer);
		return;
	}

	len += offset;

	va_list marker;
    va_start(marker, format);

	offset = vsprintf(buffer + offset, format, marker);
    //offset = _snprintf(buffer + offset, 2046 - len, format, marker);
	//if (offset <= 0 || 2046 - len == offset)
	if (offset <= 0)
	{
		free(buffer);
		return;
	}

    va_end(marker);

	len += offset;
    buffer[len] = '\n';
    buffer[len + 1] = '\0';

	EnterCriticalSection(&lock);
    struct _stat st;
    TYLUN_MEMSET(&st, 0, sizeof(struct _stat));
    if (!_stat(logfile, &st))
    {
        if (st.st_size > MAX_LOG_SIZE)
        {
            _unlink(logfile_bak);
            (void)rename(logfile, logfile_bak);
        }
    }
    
	fp = fopen(logfile, "a+");
	if (!fp)
	{
		goto back;
	}

	(void)fwrite(buffer, len + 1, 1, fp);
	fclose(fp);

#ifdef LOG_DEBUG
    printf("%s", buffer);
#endif

back:
	LeaveCriticalSection(&lock);
	free(buffer);

	return;
}

void log_MsgSys(const char* format, ...)
{
    if (!initflag || LE_SYS != (level & LE_SYS))
    {
        return;
    }
    
	int len = 0;
    int offset = 0;
	char* buffer = (char*)malloc(2048);
	SYSTEMTIME curTimeStamp;
	FILE* fp = NULL;
    DWORD taskId = GetCurrentThreadId();

	if (!buffer)
	{
		return;
	}

	memset(buffer, 0, 2048);

	GetLocalTime(&curTimeStamp);
	offset = _snprintf(buffer, 2046, "[%04d-%02d-%02d %02d:%02d:%02d][SYS][%ld]:",
		curTimeStamp.wYear, curTimeStamp.wMonth, curTimeStamp.wDay,
		curTimeStamp.wHour, curTimeStamp.wMinute, curTimeStamp.wSecond, taskId);
	if (offset <= 0 || 2046 == offset)
	{
		free(buffer);
		return;
	}

	len += offset;

	va_list marker;
    va_start(marker, format);

	offset = vsprintf(buffer + offset, format, marker);
    //offset = _snprintf(buffer + offset, 2046 - len, format, marker);
	//if (offset <= 0 || 2046 - len == offset)
	if (offset <= 0)
	{
		free(buffer);
		return;
	}

    va_end(marker);

	len += offset;
    buffer[len] = '\n';
    buffer[len + 1] = '\0';

	EnterCriticalSection(&lock);
    struct _stat st;
    TYLUN_MEMSET(&st, 0, sizeof(struct _stat));
    if (!_stat(logfile, &st))
    {
        if (st.st_size > MAX_LOG_SIZE)
        {
            _unlink(logfile_bak);
            (void)rename(logfile, logfile_bak);
        }
    }
    
	fp = fopen(logfile, "a+");
	if (!fp)
	{
		goto back;
	}

	(void)fwrite(buffer, len + 1, 1, fp);
	fclose(fp);

#ifdef LOG_DEBUG
    printf("%s", buffer);
#endif

back:
	LeaveCriticalSection(&lock);
	free(buffer);

	return;
}


void log_MsgWarn(const char* format, ...)
{
    if (!initflag || LE_WARN != (level & LE_WARN))
    {
        return;
    }
    
	int len = 0;
    int offset = 0;
	char* buffer = (char*)malloc(2048);
	SYSTEMTIME curTimeStamp;
	FILE* fp = NULL;
    DWORD taskId = GetCurrentThreadId();
    
	if (!buffer)
	{
		return;
	}

	memset(buffer, 0, 2048);

	GetLocalTime(&curTimeStamp);
	offset = _snprintf(buffer, 2046, "[%04d-%02d-%02d %02d:%02d:%02d][WARN][%ld]:",
		curTimeStamp.wYear, curTimeStamp.wMonth, curTimeStamp.wDay,
		curTimeStamp.wHour, curTimeStamp.wMinute, curTimeStamp.wSecond, taskId);
	if (offset <= 0 || 2046 == offset)
	{
		free(buffer);
		return;
	}

	len += offset;

	va_list marker;
    va_start(marker, format);

	offset = vsprintf(buffer + offset, format, marker);
    //offset = _snprintf(buffer + offset, 2046 - len, format, marker);
	//if (offset <= 0 || 2046 - len == offset)
	if (offset <= 0)
	{
		free(buffer);
		return;
	}

    va_end(marker);

	len += offset;
    buffer[len] = '\n';
    buffer[len + 1] = '\0';

	EnterCriticalSection(&lock);
    struct _stat st;
    TYLUN_MEMSET(&st, 0, sizeof(struct _stat));
    if (!_stat(logfile, &st))
    {
        if (st.st_size > MAX_LOG_SIZE)
        {
            _unlink(logfile_bak);
            (void)rename(logfile, logfile_bak);
        }
    }
    
	fp = fopen(logfile, "a+");
	if (!fp)
	{
		goto back;
	}

	(void)fwrite(buffer, len + 1, 1, fp);
	fclose(fp);
    
#ifdef LOG_DEBUG
    printf("%s", buffer);
#endif

back:
	LeaveCriticalSection(&lock);
	free(buffer);

	return;
}

void log_MsgError(const char* format, ...)
{
    if (!initflag || LE_ERROR != (level & LE_ERROR))
    {
        return;
    }
    
	int len = 0;
    int offset = 0;
	char* buffer = (char*)malloc(2048);
	SYSTEMTIME curTimeStamp;
	FILE* fp = NULL;
    DWORD taskId = GetCurrentThreadId();
    
	if (!buffer)
	{
		return;
	}

	memset(buffer, 0, 2048);

	GetLocalTime(&curTimeStamp);
	offset = _snprintf(buffer, 2046, "[%04d-%02d-%02d %02d:%02d:%02d][ERROR][%ld]:",
		curTimeStamp.wYear, curTimeStamp.wMonth, curTimeStamp.wDay,
		curTimeStamp.wHour, curTimeStamp.wMinute, curTimeStamp.wSecond, taskId);
	if (offset <= 0 || 2046 == offset)
	{
		free(buffer);
		return;
	}

	len += offset;

	va_list marker;
    va_start(marker, format);

	offset = vsprintf(buffer + offset, format, marker);
    //offset = _snprintf(buffer + offset, 2046 - len, format, marker);
	//if (offset <= 0 || 2046 - len == offset)
	if (offset <= 0)
	{
		free(buffer);
		return;
	}

    va_end(marker);

	len += offset;
    buffer[len] = '\n';
    buffer[len + 1] = '\0';

	EnterCriticalSection(&lock);
    struct _stat st;
    TYLUN_MEMSET(&st, 0, sizeof(struct _stat));
    if (!_stat(logfile, &st))
    {
        if (st.st_size > MAX_LOG_SIZE)
        {
            _unlink(logfile_bak);
            (void)rename(logfile, logfile_bak);
        }
    }
    
	fp = fopen(logfile, "a+");
	if (!fp)
	{
		goto back;
	}

	(void)fwrite(buffer, len + 1, 1, fp);
	fclose(fp);
    
#ifdef LOG_DEBUG
    printf("%s", buffer);
#endif

back:
	LeaveCriticalSection(&lock);
	free(buffer);

	return;
}

void log_SetLevel(LE_E lev, unsigned char status)
{
    if (status)
    {
        level |= lev;
        return;
    }

    level &= (~lev);
    return;
}

unsigned char log_GetLevel(LE_E lev)
{
    if (lev == (lev & level))
    {
        return 1;
    }

    return 0;
}
