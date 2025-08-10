#ifndef CXPRJDIALOG_H
#define CXPRJDIALOG_H
#include <stdint.h>
#include <QDialog>
#include "file.h"
#include "ui_cxprjdialog.h"

//根据前方图像目录自动提取相关目录
#define UNIC_FOLDER

class CxPrjDialog : public QDialog
{
    Q_OBJECT

public:
    CxPrjDialog(QWidget *parent = 0);
    ~CxPrjDialog();

public:
    void setFrontImageFolder(QString& strFrontImageFolder){m_strFrontImageFolder = strFrontImageFolder;};
    void setMarkImageFolder(QString& strMarkImageFolder){m_strMarkImageFolder = strMarkImageFolder;};
    void setOutputFolder(QString& strOutputFolder){m_strOutputFolder = strOutputFolder;};
    void setPrjFolder(QString& strPrjFolder){m_strPrjFolder    = strPrjFolder;};
    void setPrj(QString& strPrj){ui.lineEdit_ProjectName->clear();ui.lineEdit_ProjectName->setText(strPrj);};
    int32_t validate();

    QString& getFrontImageFolder(){return m_strFrontImageFolder;};
    QString& getMarkImageFolder(){return m_strMarkImageFolder;};
    QString& getOutputFolder(){return m_strOutputFolder;};
    QString& getPrjFolder(){return m_strPrjFolder;};
    void getPrj(QString& strPrj){strPrj = ui.lineEdit_ProjectName->text();};
    void show();
    int32_t getImageNames(std::vector<std::string>& vecFrontImagePaths,
        std::vector<std::string>& vecMarkImagePaths);
    
private:
    int32_t init();
    void deinit();
    int32_t replacePath(QString& szPath, char c, char r);
    int32_t readImageIndex(IMAGE_TYPE_E iat, QString& fileName, std::vector<CxImageAttr>& vecImage);
    int32_t parseImageIndex(char* buff, CxImageAttr& ia);
    int32_t savePrjSet(std::string& prjname);
    int32_t loadPrjSet(std::string& prjname);
    
private:
    std::vector<CxImageAttr> m_vecFrontImage;
    std::vector<CxImageAttr> m_vecMarkImage;
    
private:
    QString m_strFrontImageFolder;
    QString m_strMarkImageFolder;
    QString m_strOutputFolder;
    QString m_strPrjFolder;

private:
#ifdef UNIC_FOLDER
    int buildMarkFolderFromFrontFolder(QString& szPathin, QString& markFolder);
    int buildPrjFolderFromFrontFolder(QString& szPathin, QString& prjFolder);
    int buildOutputFolderFromFrontFolder(QString& szPathin, QString& outputFolder);
#endif
    
private slots:
    void OnBrowseFrontImageFolder();
    void OnBrowseMarkImageFolder();
    void OnBrowseOutputFolder();
    void OnBrowsePrjFolder();
    void OnOK();
    void OnCancel();
    
private:
    Ui::CxPrjDialog ui;
};

#endif // CXPRJDIALOG_H
