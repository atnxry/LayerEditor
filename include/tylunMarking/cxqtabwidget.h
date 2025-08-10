#ifndef CXQTABWIDGET_H
#define CXQTABWIDGET_H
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
#include "ui_cxqtabwidget.h"

class CxQTabwidget : public QWidget
{
    Q_OBJECT

public:
    CxQTabwidget(QWidget *parent = 0);
    ~CxQTabwidget();

private slots:
    void OnNotifyCanvas(CxCanvas* canvas);
    void OnNotifyCurrentChanged(int index);
    
signals:
    void notifyCanvas(CxCanvas* canvas);
    void notifyBitumenClicked();
    void notifyCementClicked();

private:
    Ui::CxQTabwidget ui;
};

#endif // CXQTABWIDGET_H
