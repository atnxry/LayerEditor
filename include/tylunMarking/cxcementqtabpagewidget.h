#ifndef CXCEMENTQTABPAGEWIDGET_H
#define CXCEMENTQTABPAGEWIDGET_H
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
#include "ui_cxcementqtabpagewidget.h"

class CxCementQTabPageWidget : public QWidget
{
    Q_OBJECT

public:
    CxCementQTabPageWidget(QWidget *parent = 0);
    ~CxCementQTabPageWidget();
private:
    int32_t init();
    void deinit();

private:
    CxCanvas m_canvas;
    
private slots:
    void OnAckCementRoadIllTypeClicked();
    void OnAckNotifyCementClicked();
    
signals:
    void notifyCementCanvas(CxCanvas* canvas);

private:
    Ui::CxCementQTabPageWidget ui;
};

#endif // CXCEMENTQTABPAGEWIDGET_H
