#ifndef CXBITUMENQTABPAGEWIDGET_H
#define CXBITUMENQTABPAGEWIDGET_H
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <iostream>
#include <string.h> /* std::string */
#include <string>   /* std::string overroaded operator */
#include <vector>
#include <stdint.h>
#include <windows.h> /* HANDLE */
#include <QWidget>
#include "private_def.h"
#include "tools_pub.h"
#include "canvas.h"
#include "ui_cxbitumenqtabpagewidget.h"

class CxBitumenQTabPageWidget : public QWidget
{
    Q_OBJECT

public:
    CxBitumenQTabPageWidget(QWidget *parent = 0);
    ~CxBitumenQTabPageWidget();
private:
    int32_t init();
    void deinit();

private:
    CxCanvas m_canvas;
    
private slots:
    void OnAckBitumenRoadIllTypeClicked();
    void OnAckNotifyBitumenClicked();
    
signals:
    void notifyBitumenCanvas(CxCanvas* canvas);

private:
    Ui::CxBitumenQTabPageWidget ui;
};

#endif // CXBITUMENQTABPAGEWIDGET_H
