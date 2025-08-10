#ifndef TYLUN_MARKING_H
#define TYLUN_MARKING_H
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <iostream>
#include <string.h> /* std::string */
#include <string>   /* std::string overroaded operator */
#include <vector>
#include <map>
#include <QtGui/QMainWindow>
#include "ui_tylunMarking.h"
#include "private_def.h"
#include "marker.h"
#include "cxprjdialog.h"
#include "data_container.h"
#include "auth.h"

#define ACTION_SAVE_CUR_IMAGE    (0x1)
#define ACTION_SAVE_CUR_PROJECT  (0x2)
#define ACTION_SAVE_ALL_PROJECT  (0x4)
#define ACTION_CLOSE_CUR_PROJECT (0x8)
#define ACTION_CLOSE_ALL_PROJECT (0x10)

class tylunMarking : public QMainWindow
{
    Q_OBJECT

public:
    tylunMarking(int32_t authchk = 0, QWidget *parent = 0, Qt::WFlags flags = 0);
    ~tylunMarking();

public:
    void sendAuthNotify(int status);
    
protected:
    void closeEvent(QCloseEvent* event);
    void keyReleaseEvent(QKeyEvent *event);
    
private:
    CxMarker m_marker;
    std::vector<CxMarkLayerFilePath> m_vecLayerPath;
    uint32_t m_saveType;
    CxAuthChkr* m_achkr;
    
private:
    int init(int32_t authchk);
    void deinit();
    void refreshLastNextPushbutton(CxMarkFolder* markFolder);
    void refreshLastNextLineEdit(CxMarkFolder* markFolder);
    void openPrj(CxPrjDialog* prjdlg);
    void refreshUI();

private:
    void closeCurrentProject();
    void saveCurrentProject();
    void closeAllProject();
    void saveAllProject();
    
private slots:
    void OnSysAbout();
    void OnSysTechSupport();
    
    void OnSysOpenProject();
    void OnSysCreateProject();
    void OnSysSaveCurrentImage();
    void OnSysSaveCurrentProject();
    void OnSysSaveAllProject();
    void OnSysCloseCurrentProject();
    void OnSysCloseAllProject();
    void OnSysExit();
    void OnSysLogDebugOn();
    void OnSysLogDebugOff();
    
    void OnMarkLastImage();
    void OnMarkNextImage();
    void OnMarkGotoImage();

    void OnNotifyUpdateUI(int curMarkFolderIndex, int curMarkImageIndex);
    void OnAckUpdateImageFront(CxMarkImage* frontImage);
    void OnAckUpdateImageMark(CxMarkImage* markImage, CxMarkLayerContainer* layerContainer);
    void OnAckSaveCurrentImage(int32_t status);
    void OnNotifyMarkOperationState(MARK_ACTION_E action, MARK_OPERA_E markOperation);
    void OnNotifyAuthCheck(int status);
    
signals:
    void notifyAuthCheck(int status);
    void notifyUpdateUI(int curMarkFolderIndex, int curMarkImageIndex);
    void notifyUpdateImageFront(CxMarkImage* frontImage);
    void notifyUpdateImageMark(CxMarkImage* markImage, CxMarkLayerContainer* layerContainer);
    void notifySaveCurrentImage();
    
private:
    Ui::tylunMarkingClass ui;
};

#endif // TYLUN_MARKING_H
