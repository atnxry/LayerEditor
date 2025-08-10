/*************************************************************************
*Copyright (C), 2023-2030, tanhuang
**************************************************************************
*@文件名称:
*   log.h
*@文件描述:
*   日志相关数据结构及函数接口声明头文件
*@版本信息:
*   v0.1
*@修改历史:
*   1).created by tanhuang, 2023/8/2
*************************************************************************/
#ifndef __LOG_H__
#define __LOG_H__

#include "tools_def.h"

typedef enum
{
    LE_TRACE    = 0x1,
    LE_DEBUG    = 0x2,
    LE_INFO     = 0x4,
    LE_SYS      = 0x8,
    LE_WARN     = 0x10,
    LE_ERROR    = 0x20,
    LE_ALL      = LE_TRACE | LE_DEBUG | LE_INFO | LE_SYS | LE_WARN | LE_ERROR,
}LE_E;

int TOOLS_API log_Init(const char* file);
void TOOLS_API log_MsgTrace(const char* format, ...);
void TOOLS_API log_MsgDebug(const char* format, ...);
void TOOLS_API log_MsgInfo(const char* format, ...);
void TOOLS_API log_MsgSys(const char* format, ...);
void TOOLS_API log_MsgWarn(const char* format, ...);
void TOOLS_API log_MsgError(const char* format, ...);
void TOOLS_API log_SetLevel(LE_E level, unsigned char status);
unsigned char TOOLS_API log_GetLevel(LE_E level);

#define LOG_Init        log_Init
#define LOG_MsgTrace    log_MsgTrace
#define LOG_MsgDebug    log_MsgDebug
#define LOG_MsgInfo     log_MsgInfo
#define LOG_MsgSys      log_MsgSys
#define LOG_MsgWarn     log_MsgWarn
#define LOG_MsgError    log_MsgError
#define LOG_SetLevel    log_SetLevel
#define LOG_GetLevel    log_GetLevel


#endif