/*************************************************************************
*Copyright (C), 2023-2030, tanhuang
**************************************************************************
*@文件名称:
*   cxqlabel.h
*@文件描述:
*   自定义QLabel图像控件相关数据结构及函数接口声明头文件
*   (1).Qt类由VS工具自动添加生成,并生成编码格式为GB2312/936格式的头文件和源
*       文件
*   (2).不能修改VS自动生成的文件编码格式,否则,会导致编译错误!!!!!!!
*@版本信息:
*   v0.1
*@修改历史:
*   1).created by tanhuang, 2023/8/25
*************************************************************************/
#ifndef CXQLABEL_H
#define CXQLABEL_H
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <iostream>
#include <string.h> /* std::string */
#include <string>   /* std::string overroaded operator */
#include <vector>
#include <windows.h> /* HANDLE */
#include <QLabel>
#include <QPaintEvent>
#include <QVector>
#include <QPoint>
#include <QPen>
#include "private_def.h"
#include "tools_pub.h"
#include "ui_cxqlabel.h"
#include "imagepair.h"
#include "canvas.h"

typedef enum tagCXQLABEL_MOUSE_STATE_E
{
    CXQLABEL_MOUSE_INIT        = 0,
    CXQLABEL_MOUSE_PRESSED_1ST = 1,
    CXQLABEL_MOUSE_RELEASE_1ST = 2,
    CXQLABEL_MOUSE_PRESSED_2ND = 3,
    CXQLABEL_MOUSE_RELEASE_2ND = CXQLABEL_MOUSE_INIT,
}CXQLABEL_MOUSE_STATE_E;

typedef enum tagCXQLABEL_TYPE_E
{
    CXQLABEL_FRONT,
    CXQLABEL_MARK,
}CXQLABEL_TYPE_E;

class CxQLabel : public QLabel
{
    Q_OBJECT

public:
    CxQLabel(QWidget *parent = 0);
    ~CxQLabel();

public:
    int setMarkOperation(MARK_OPERA_E markOperation);
    MARK_OPERA_E getMarkOperation();

public:
    void setImagePixelWidth(int32_t imagePixelWidth);
    void setImagePixelHeight(int32_t imagePixelHeight);
    int32_t getImagePixelWidth(){return m_imagePixelWidth;}
    int32_t getImagePixelHeight(){return m_imagePixelHeight;}
    void setUnitRectWidth(double unitRectWidth);
    void setUnitRectHeight(double unitRectHeight);
    double getUnitRectWidth(){return m_unitRectWidth;}
    double getUnitRectHeight(){return m_unitRectHeight;}
    void setDrawPenWidth(int32_t drawPenWidth);
    int32_t getDrawPenWidth(){return m_drawPenWidth;}
    void setImageNil(QImage& image);
    
private:
    int32_t m_imagePixelWidth;
    int32_t m_imagePixelHeight;
    double m_unitRectWidth;
    double m_unitRectHeight;
    int32_t m_drawPenWidth;
    int32_t m_valid;
    
protected:
    void setMouseState(CXQLABEL_MOUSE_STATE_E state);
    CXQLABEL_MOUSE_STATE_E getMouseState()const;
    int32_t m_imageLayerCurIndex;
    MARK_OPERA_E m_markOperation;
    QRectF m_curOprRect;
    HANDLE m_containerLock;
    HANDLE m_imageLock;
    HANDLE m_canvasLock;
    
private:
    CXQLABEL_MOUSE_STATE_E m_mouse_state;
    QPen m_penDrawLine;
    QImage m_image;
    CxMarkImage m_markImage;//low copy
    CxMarkLayerContainer m_markImageLayerContainer;
    CXQLABEL_TYPE_E m_cxqlabel_type;
    CxCanvas m_canvas;
    
    void init();
    void deinit();
    void lockContainer();
    void unlockContainer();
    void lockImage();
    void unlockImage();
    void lockCanvas();
    void unlockCanvas();
    
protected:
    void mousePressEvent(QMouseEvent* ev);
    void mouseReleaseEvent(QMouseEvent* ev);
    void mouseMoveEvent(QMouseEvent* ev);
    void paintEvent(QPaintEvent* ev);

private:
    
#ifdef CXQLABEL_DEBUG
    void enterEvent(QEvent* ev);
    void leaveEvent(QEvent* ev);
#endif

private slots:
    void OnNotifyUpdateImageFront(CxMarkImage* frontImage);
    void OnNotifyUpdateImageMark(CxMarkImage* markImage, CxMarkLayerContainer* layerContainer);
    void OnNotifyCanvas(CxCanvas* canvas);
    void OnNotifySaveCurrentImage();
    void OnNotifySaveCurrentImageTmp();
    
signals:
    void ackUpdateImageFront(CxMarkImage* frontImage);
    void ackUpdateImageMark(CxMarkImage* markImage, CxMarkLayerContainer* layerContainer);
    void ackSaveCurrentImage(int32_t status);
    
    void notifyMarkOperationState(MARK_ACTION_E action, MARK_OPERA_E markOperation);

private:
    Ui::CxQLabel ui;
};

#endif // CXQLABEL_H
