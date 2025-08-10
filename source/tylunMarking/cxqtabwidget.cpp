#include "cxqtabwidget.h"

CxQTabwidget::CxQTabwidget(QWidget *parent)
    : QWidget(parent)
{
    ui.setupUi(this);
    QObject::connect(ui.tabBitumen, SIGNAL(notifyBitumenCanvas(CxCanvas*)), this, SLOT(OnNotifyCanvas(CxCanvas*)));
    QObject::connect(ui.tabCement, SIGNAL(notifyCementCanvas(CxCanvas*)), this, SLOT(OnNotifyCanvas(CxCanvas*)));
    QObject::connect(ui.tabWidget, SIGNAL(currentChanged(int)), this, SLOT(OnNotifyCurrentChanged(int)));

    QObject::connect(this, SIGNAL(notifyBitumenClicked()), ui.tabBitumen, SLOT(OnAckNotifyBitumenClicked()));
    QObject::connect(this, SIGNAL(notifyCementClicked()), ui.tabCement, SLOT(OnAckNotifyCementClicked()));
    
    ui.tabWidget->setCurrentIndex(0);
}

CxQTabwidget::~CxQTabwidget()
{

}

void CxQTabwidget::OnNotifyCanvas(CxCanvas* canvas)
{
    emit notifyCanvas(canvas);
    return;
}

void CxQTabwidget::OnNotifyCurrentChanged(int index)
{
    if (0 == index)
    {
        emit notifyBitumenClicked();
        return;
    }

    if (1 == index)
    {
        emit notifyCementClicked();
        return;
    }
    
    return;
}

