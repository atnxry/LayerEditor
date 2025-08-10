#include <iostream>
#include <string.h> /* std::string */
#include <string>   /* std::string overwrite */
#include <vector>
#include <atlstr.h>
#include <QFileDialog>
#include <QDir>
#include <QMessageBox>
#include "private_def.h"
#include "tools_pub.h"
#include "cxprjdialog.h"
#include "markup.h"

CxPrjDialog::CxPrjDialog(QWidget *parent)
    : QDialog(parent)
{
    ui.setupUi(this);
    setWindowFlags((Qt::WindowFlags)(windowFlags() & (~Qt::WindowContextHelpButtonHint)));

    int32_t status = init();
    if (ERRNO_ESUCCESS != status)
    {
        LOG_MsgError("CxPrjDialog init failed, status:%d", status);
        exit(1);
    }
}

CxPrjDialog::~CxPrjDialog()
{
    deinit();
}

int CxPrjDialog::replacePath(QString& szPath, char c, char r)
{
    if (QString("") == szPath)
    {
        return ERRNO_EINVAL;
    }

    szPath = TYLUN_QSTR_UTF82ANSI(szPath);
    
    char* chFolder = strdup(szPath.toStdString().c_str());
    if (NULL == chFolder)
    {
        LOG_MsgWarn("strdup %s failed", szPath.toStdString().c_str());
        return ERRNO_ENOMEM;
    }

    TOOLS_StringReplace(chFolder, '\\', '/');
    szPath = TYLUN_QSTR_ANSI2UTF8(chFolder);
    
    TYLUN_DELETE(chFolder);
    return ERRNO_ESUCCESS;
}

int32_t CxPrjDialog::init()
{
    QObject::connect(ui.pushButton_BrowseFrontImageFolder, SIGNAL(clicked()), this, SLOT(OnBrowseFrontImageFolder()));

    //如果自动解析路径,则需要关闭ui点击按钮
#ifndef UNIC_FOLDER
    QObject::connect(ui.pushButton_BrowseMarkImageFolder, SIGNAL(clicked()), this, SLOT(OnBrowseMarkImageFolder()));
    QObject::connect(ui.pushButton_BrowseOutputFolder, SIGNAL(clicked()), this, SLOT(OnBrowseOutputFolder()));
    QObject::connect(ui.pushButton_BrowsePrjFolder, SIGNAL(clicked()), this, SLOT(OnBrowsePrjFolder()));
#endif

    QObject::connect(ui.pushButtonOK, SIGNAL(clicked()), this, SLOT(OnOK()));
    QObject::connect(ui.pushButtonCancel, SIGNAL(clicked()), this, SLOT(OnCancel()));

#ifdef HAVE_DEFAULT_PRJSET
    m_strFrontImageFolder   = QDir::currentPath();
    m_strMarkImageFolder    = QDir::currentPath();
    m_strOutputFolder       = QDir::currentPath();
    m_strPrjFolder          = QDir::currentPath();

    replacePath(m_strFrontImageFolder, '\\', '/');
    replacePath(m_strMarkImageFolder, '\\', '/');
    replacePath(m_strOutputFolder, '\\', '/');
    replacePath(m_strPrjFolder, '\\', '/');
    
    ui.lineEdit_FrontImageFolder->setText(m_strFrontImageFolder);
    ui.lineEdit_MarkImageFolder->setText(m_strMarkImageFolder);
    ui.lineEdit_OutputFolder->setText(m_strOutputFolder);
    ui.lineEdit_PrjFolder->setText(m_strPrjFolder);
#else
    ui.lineEdit_FrontImageFolder->setText(QString(""));
    ui.lineEdit_MarkImageFolder->setText(QString(""));
    ui.lineEdit_OutputFolder->setText(QString(""));
    ui.lineEdit_PrjFolder->setText(QString(""));
#endif

#ifdef UNIC_FOLDER
    ui.pushButton_BrowseMarkImageFolder->hide();
    ui.pushButton_BrowsePrjFolder->hide();
    ui.pushButton_BrowseOutputFolder->hide();
#endif
    
    setPrj(TYLUN_QSTR_ANSI2UTF8("tylunMark1"));
    m_vecFrontImage.clear();
    m_vecMarkImage.clear();
    
    return ERRNO_ESUCCESS;
}

void CxPrjDialog::deinit()
{
    m_vecFrontImage.clear();
    m_vecMarkImage.clear();
    
    return;
}

#ifdef UNIC_FOLDER
int CxPrjDialog::buildMarkFolderFromFrontFolder(QString& szPathin, QString& markFolder)
{
    if (QString("") == szPathin)
    {
        return ERRNO_EINVAL;
    }

    markFolder = TYLUN_QSTR_UTF82ANSI(szPathin);
    
    char* chFolder = strdup(markFolder.toStdString().c_str());
    if (NULL == chFolder)
    {
        LOG_MsgWarn("strdup %s failed", markFolder.toStdString().c_str());
        return ERRNO_ENOMEM;
    }

    char* ptr = NULL;
    char* baseptr = NULL;
    char* dirptr = NULL;
    int slashnr = 0;
    
    ptr = (char*)(chFolder + strlen(chFolder));
    while (ptr >= chFolder)
    {
        if (*ptr == '/')
        {
            slashnr++;
            
            if (NULL == baseptr)
            {
                baseptr = ptr + 1;
                ptr--;
                
                continue;
            }

            *ptr = '\0';
            dirptr = ptr + 1;
            
            break;
        }
        
        ptr--;
    }

    if (slashnr < 2 || NULL == dirptr || NULL == baseptr)
    {
        LOG_MsgError("invalid front dir, chFolder:%s", chFolder);
        
        TYLUN_FREE(chFolder);
        return ERRNO_EINVAL;
    }

    char _markFolder[512] = {0};
    int offset = _snprintf(_markFolder, TYLUN_DIM(_markFolder), "%s/%s/%s", chFolder, "Images", baseptr);
    TYLUN_FREE(chFolder);
    if (offset <= 0 || offset == TYLUN_DIM(_markFolder))
    {
        LOG_MsgError("build markFolder failed");
        return ERRNO_EIO;
    }
    
    markFolder = TYLUN_QSTR_ANSI2UTF8(_markFolder);
    
    LOG_MsgDebug("build markFolder success, _markFolder:%s", _markFolder);
    return ERRNO_ESUCCESS;
}

int CxPrjDialog::buildPrjFolderFromFrontFolder(QString& szPathin, QString& prjFolder)
{
    if (QString("") == szPathin)
    {
        return ERRNO_EINVAL;
    }

    prjFolder = TYLUN_QSTR_UTF82ANSI(szPathin);
    
    char* chFolder = strdup(prjFolder.toStdString().c_str());
    if (NULL == chFolder)
    {
        LOG_MsgWarn("strdup %s failed", prjFolder.toStdString().c_str());
        return ERRNO_ENOMEM;
    }

    char* ptr = NULL;
    char* baseptr = NULL;
    char* dirptr = NULL;
    int slashnr = 0;
    
    ptr = (char*)(chFolder + strlen(chFolder));
    while (ptr >= chFolder)
    {
        if (*ptr == '/')
        {
            slashnr++;
            
            if (NULL == baseptr)
            {
                baseptr = ptr + 1;
                ptr--;
                
                continue;
            }

            *ptr = '\0';
            dirptr = ptr + 1;
            
            break;
        }
        
        ptr--;
    }

    if (slashnr < 2 || NULL == dirptr || NULL == baseptr)
    {
        LOG_MsgError("invalid prjFolder dir, chFolder:%s", chFolder);
        
        TYLUN_FREE(chFolder);
        return ERRNO_EINVAL;
    }

    char _prjFolder[512] = {0};
    int offset = _snprintf(_prjFolder, TYLUN_DIM(_prjFolder), "%s/%s/%s", chFolder, "XML/.tylun.proj", baseptr);
    TYLUN_FREE(chFolder);
    if (offset <= 0 || offset == TYLUN_DIM(_prjFolder))
    {
        LOG_MsgError("build prjFolder failed");
        return ERRNO_EIO;
    }
    
    prjFolder = TYLUN_QSTR_ANSI2UTF8(_prjFolder);
    
    LOG_MsgDebug("build prjFolder success, _prjFolder:%s", _prjFolder);
    return ERRNO_ESUCCESS;
}

int CxPrjDialog::buildOutputFolderFromFrontFolder(QString& szPathin, QString& outputFolder)
{
    if (QString("") == szPathin)
    {
        return ERRNO_EINVAL;
    }

    outputFolder = TYLUN_QSTR_UTF82ANSI(szPathin);
    
    char* chFolder = strdup(outputFolder.toStdString().c_str());
    if (NULL == chFolder)
    {
        LOG_MsgWarn("strdup %s failed", outputFolder.toStdString().c_str());
        return ERRNO_ENOMEM;
    }

    char* ptr = NULL;
    char* baseptr = NULL;
    char* dirptr = NULL;
    int slashnr = 0;
    
    ptr = (char*)(chFolder + strlen(chFolder));
    while (ptr >= chFolder)
    {
        if (*ptr == '/')
        {
            slashnr++;
            
            if (NULL == baseptr)
            {
                baseptr = ptr + 1;
                ptr--;
                
                continue;
            }

            *ptr = '\0';
            dirptr = ptr + 1;
            
            break;
        }
        
        ptr--;
    }

    if (slashnr < 2 || NULL == dirptr || NULL == baseptr)
    {
        LOG_MsgError("invalid outputFolder dir, chFolder:%s", chFolder);
        
        TYLUN_FREE(chFolder);
        return ERRNO_EINVAL;
    }

    char _outputFolder[512] = {0};
    int offset = _snprintf(_outputFolder, TYLUN_DIM(_outputFolder), "%s/%s/%s", chFolder, "XML/", baseptr);
    TYLUN_FREE(chFolder);
    if (offset <= 0 || offset == TYLUN_DIM(_outputFolder))
    {
        LOG_MsgError("build outputFolder failed");
        return ERRNO_EIO;
    }
    
    outputFolder = TYLUN_QSTR_ANSI2UTF8(_outputFolder);
    
    LOG_MsgDebug("build outputFolder success, _outputFolder:%s", _outputFolder);
    return ERRNO_ESUCCESS;
}


#endif

void CxPrjDialog::OnBrowseFrontImageFolder()
{
    QString qstrFolder = QFileDialog::getExistingDirectory(this, (CXQTREEVIEW_POPMENU_OPEN_TIPS), tr("."));
    
    if (QString("") == qstrFolder)
    {
        LOG_MsgDebug("OnBrowseFrontImageFolder canceled");
        return;
    }

    replacePath(qstrFolder, '\\', '/');
    if (m_strFrontImageFolder != qstrFolder)
    {
        m_strFrontImageFolder = qstrFolder;
        ui.lineEdit_FrontImageFolder->setText(m_strFrontImageFolder);
    }

#ifdef UNIC_FOLDER
    {
        QString tmpqstrFolder = qstrFolder;
        QString& markFolder = QString("");
        int status = buildMarkFolderFromFrontFolder(tmpqstrFolder, markFolder);
        if (ERRNO_ESUCCESS != status)
        {
            LOG_MsgError("build markFolder failed, status:%d", status);
            return;
        }
        
        if (m_strMarkImageFolder != markFolder)
        {
            m_strMarkImageFolder = markFolder;
            ui.lineEdit_MarkImageFolder->setText(m_strMarkImageFolder);
        }
    }

    {
        QString tmpqstrFolder = qstrFolder;
        QString& prjFolder = QString("");
        int status = buildPrjFolderFromFrontFolder(tmpqstrFolder, prjFolder);
        if (ERRNO_ESUCCESS != status)
        {
            LOG_MsgError("build prjFolder failed, status:%d", status);
            return;
        }
        
        if (m_strPrjFolder != prjFolder)
        {
            m_strPrjFolder = prjFolder;
            ui.lineEdit_PrjFolder->setText(m_strPrjFolder);
        }

        std::string ansiprjFolder = std::string(TYLUN_QSTR_UTF82ANSI(m_strPrjFolder));
        (void)TOOLS_Mkdir(ansiprjFolder.c_str());
    }

    {
        QString tmpqstrFolder = qstrFolder;
        QString& markFolder = QString("");
        int status = buildOutputFolderFromFrontFolder(tmpqstrFolder, markFolder);
        if (ERRNO_ESUCCESS != status)
        {
            LOG_MsgError("build markFolder failed, status:%d", status);
            return;
        }
        
        if (m_strOutputFolder != markFolder)
        {
            m_strOutputFolder = markFolder;
            ui.lineEdit_OutputFolder->setText(m_strOutputFolder);
        }

        std::string ansioutputFolder = std::string(TYLUN_QSTR_UTF82ANSI(m_strOutputFolder));
        (void)TOOLS_Mkdir(ansioutputFolder.c_str());
    }
#endif
    
    return;
}

void CxPrjDialog::OnBrowseMarkImageFolder()
{
    QString qstrFolder = QFileDialog::getExistingDirectory(this, (CXQTREEVIEW_POPMENU_OPEN_TIPS), tr("."));
    if (QString("") == qstrFolder)
    {
        LOG_MsgDebug("OnBrowseMarkImageFolder canceled");
        return;
    }

    replacePath(qstrFolder, '\\', '/');
    if (m_strMarkImageFolder != qstrFolder)
    {
        m_strMarkImageFolder = qstrFolder;
        ui.lineEdit_MarkImageFolder->setText(m_strMarkImageFolder);
    }
    
    return;
}

void CxPrjDialog::OnBrowseOutputFolder()
{
    QString qstrFolder = QFileDialog::getExistingDirectory(this, (CXQTREEVIEW_POPMENU_OPEN_TIPS), tr("."));
    if (QString("") == qstrFolder)
    {
        LOG_MsgDebug("OnBrowseOutputFolder canceled");
        return;
    }

    replacePath(qstrFolder, '\\', '/');
    if (m_strOutputFolder != qstrFolder)
    {
        m_strOutputFolder = qstrFolder;
        ui.lineEdit_OutputFolder->setText(m_strOutputFolder);
    }
    
    return;
}

void CxPrjDialog::OnBrowsePrjFolder()
{
    QString qstrFolder = QFileDialog::getExistingDirectory(this, (CXQTREEVIEW_POPMENU_OPEN_TIPS), tr("."));
    if (QString("") == qstrFolder)
    {
        LOG_MsgDebug("OnBrowsePrjFolder canceled");
        return;
    }

    replacePath(qstrFolder, '\\', '/');
    if (m_strPrjFolder != qstrFolder)
    {
        m_strPrjFolder = qstrFolder;
        ui.lineEdit_PrjFolder->setText(m_strPrjFolder);
    }
    
    return;
}

int32_t CxPrjDialog::validate()
{
    int32_t status = 0;
    QString fileName = m_strFrontImageFolder + TYLUN_QSTR_ANSI2UTF8("/fileindex.txt");
    QString prjName = ui.lineEdit_ProjectName->text();
    
    if (QString("") == prjName)
    {
        CXGUI_MSGBOX(CXGUI_MSGBOX_NO_PRJNAME);
        return ERRNO_EINVAL;
    }
    
    status = readImageIndex(IMAGE_FRONT, fileName, m_vecFrontImage);
    if (ERRNO_ESUCCESS != status)
    {
        CXGUI_MSGBOX(CXGUI_MSGBOX_LOAD_INDEX_FILE_FAILED);
        return status;
    }

    fileName = m_strMarkImageFolder + TYLUN_QSTR_ANSI2UTF8("/fileindex.txt");
    status = readImageIndex(IMAGE_MARK, fileName, m_vecMarkImage);
    if (ERRNO_ESUCCESS != status)
    {
        CXGUI_MSGBOX(CXGUI_MSGBOX_LOAD_INDEX_FILE_FAILED);
        return status;
    }

    status = loadPrjSet(std::string(prjName.toStdString().c_str()));
    if (ERRNO_ESUCCESS != status)
    {
        LOG_MsgError("loadPrjSet failed, status:%d", status);
        return status;
    }
    
    return ERRNO_ESUCCESS;
}

struct prjset_t
{
    const char* prjname;
    const char* prjFolder;
    const char* frontImageFolder;
    const char* markImageFolder;
    const char* outputFolder;
};

static int32_t checkPrjSet(const char* entry, const char* file, void* ctxt)
{
    struct prjset_t* prjset = (struct prjset_t*)ctxt;
    int32_t matchFieldNr = 0;
    
    if (strcmp(entry, prjset->prjname))
    {
        return 0;
    }

    CMarkup xml;
    std::string xmlFile = std::string(file);
    
    if (!XML_LOAD(&xml, xmlFile))
    {
        LOG_MsgDebug("load checkPrjSet XML %s failed", xmlFile.c_str());
        return 1;
    }
    
    LOG_MsgDebug("checkPrjSet, xmlFile:%s", xmlFile.c_str());

    XML_RESET_MAIN_POS(&xml);
    XML_FIND_NODE_INTO_OR_RETURN_RESULT(&xml, XML_NODE_ROOT, ERRNO_ENOENT);

    while (XML_FIND_NODE(&xml, NULL))
    {
        std::string node = XML_NODE_TAG_NAME(&xml);
        std::string value = XML_NODE_ATTR_READ(&xml, XML_NODE_FIELD_VALUE);

        LOG_MsgDebug("node:%s, value:%s", node.c_str(), value.c_str());

        if (std::string(XML_NODE_PRJ_NAME) == node)
        {
            std::string prjname = value + std::string(WORKSPACE_POSTFIX);
            
            LOG_MsgDebug("prjset->prjname:%s, prjname:%s", prjset->prjname, prjname.c_str());
            if (std::string(prjset->prjname) == prjname)
            {
                matchFieldNr++;
            }

            continue;
        }

        if (std::string(XML_NODE_PRJ_FOLDER) == node)
        {
            LOG_MsgDebug("prjset->prjFolder:%s, value:%s", prjset->prjFolder, value.c_str());
            if (std::string(prjset->prjFolder) == value)
            {
                matchFieldNr++;
            }

            continue;
        }
    }

    XML_NODE_OUT(&xml);

    LOG_MsgDebug("matchFieldNr:%d", matchFieldNr);
    return (matchFieldNr >= 2)? 1 : 0;
}

int32_t CxPrjDialog::loadPrjSet(std::string& prjname)
{
    std::string prjFolder = std::string(TYLUN_QSTR_UTF82ANSI(m_strPrjFolder));
    std::string prjFile = prjname  + std::string(WORKSPACE_POSTFIX);
    
    struct prjset_t prjset;
    prjset.prjname = prjFile.c_str();
    prjset.prjFolder = prjFolder.c_str();
    prjset.frontImageFolder = TYLUN_QSTR_UTF82ANSI(m_strFrontImageFolder);
    prjset.markImageFolder = TYLUN_QSTR_UTF82ANSI(m_strMarkImageFolder);
    prjset.outputFolder = TYLUN_QSTR_UTF82ANSI(m_strOutputFolder);

    LOG_MsgDebug("loadPrjSet");
    LOG_MsgDebug("prjname           : %s", prjname.c_str());
    LOG_MsgDebug("prjFolder         : %s", prjFolder.c_str());
    LOG_MsgDebug("prjFile           : %s", prjFile.c_str());
    
    LOG_MsgDebug("prjset.prjname    : %s", prjset.prjname);
    LOG_MsgDebug("prjset.prjFolder  : %s", prjset.prjFolder);
    LOG_MsgDebug("frontImageFolder  : %s", prjset.frontImageFolder);
    LOG_MsgDebug("markImageFolder   : %s", prjset.markImageFolder);
    LOG_MsgDebug("outputFolder      : %s", prjset.outputFolder);
    
    int32_t status = TOOLS_CheckFolderFile(prjFolder.c_str(), checkPrjSet, (void*)&prjset);
    if (ERRNO_EEXIST != status)
    {
        CXGUI_MSGBOX(CXGUI_MSGBOX_CREAT_PRJ_FAILED);
        return status;
    }

    return ERRNO_ESUCCESS;
}

int32_t CxPrjDialog::savePrjSet(std::string& prjname)
{
    std::string prjFolder = std::string(TYLUN_QSTR_UTF82ANSI(m_strPrjFolder));
    std::string prjFile = prjname  + std::string(WORKSPACE_POSTFIX);
    
    (void)TOOLS_Mkdir(prjFolder.c_str());

    struct prjset_t prjset;
    prjset.prjname = prjFile.c_str();
    prjset.prjFolder = prjFolder.c_str();
    prjset.frontImageFolder = TYLUN_QSTR_UTF82ANSI(m_strFrontImageFolder);
    prjset.markImageFolder = TYLUN_QSTR_UTF82ANSI(m_strMarkImageFolder);
    prjset.outputFolder = TYLUN_QSTR_UTF82ANSI(m_strOutputFolder);

    LOG_MsgDebug("savePrjSet");
    LOG_MsgDebug("prjname           : %s", prjname.c_str());
    LOG_MsgDebug("prjFolder         : %s", prjFolder.c_str());
    LOG_MsgDebug("prjFile           : %s", prjFile.c_str());
    
    LOG_MsgDebug("prjset.prjname    : %s", prjset.prjname);
    LOG_MsgDebug("prjset.prjFolder  : %s", prjset.prjFolder);
    LOG_MsgDebug("frontImageFolder  : %s", prjset.frontImageFolder);
    LOG_MsgDebug("markImageFolder   : %s", prjset.markImageFolder);
    LOG_MsgDebug("outputFolder      : %s", prjset.outputFolder);
    
    int32_t status = TOOLS_CheckFolderFile(prjFolder.c_str(), checkPrjSet, (void*)&prjset);
    if (ERRNO_ESUCCESS != status)
    {
        if (ERRNO_EEXIST == status)
        {
            CXGUI_MSGBOX(CXQTREEVIEW_PROJECT_EXIST);
            return status;
        }

        CXGUI_MSGBOX(CXGUI_MSGBOX_CREAT_PRJ_FAILED);
        return status;
    }

    {
        CMarkup xml;
        std::string xmlFile = prjFolder + std::string("/") + std::string(prjset.prjname);

        XML_HDR(&xml);
        XML_NODE_NEW_INTO(&xml, XML_NODE_ROOT);
            XML_NODE_NEW(&xml, XML_NODE_PRJ_NAME);
            XML_ATTR_ADD(&xml, XML_NODE_FIELD_VALUE, prjname);

            XML_NODE_NEW(&xml, XML_NODE_PRJ_FOLDER);
            XML_ATTR_ADD(&xml, XML_NODE_FIELD_VALUE, std::string(TYLUN_QSTR_UTF82ANSI(m_strPrjFolder)));

            XML_NODE_NEW(&xml, XML_NODE_PRJ_FRONT_FOLDER);
            XML_ATTR_ADD(&xml, XML_NODE_FIELD_VALUE, std::string(TYLUN_QSTR_UTF82ANSI(m_strFrontImageFolder)));

            XML_NODE_NEW(&xml, XML_NODE_PRJ_MARK_FOLDER);
            XML_ATTR_ADD(&xml, XML_NODE_FIELD_VALUE, std::string(TYLUN_QSTR_UTF82ANSI(m_strMarkImageFolder)));

            XML_NODE_NEW(&xml, XML_NODE_PRJ_OUTPUT_FOLDER);
            XML_ATTR_ADD(&xml, XML_NODE_FIELD_VALUE, std::string(TYLUN_QSTR_UTF82ANSI(m_strOutputFolder)));
        XML_NODE_OUT(&xml);
        XML_SAVE(&xml, xmlFile);
    }
    
    return ERRNO_ESUCCESS;
}

void CxPrjDialog::OnOK()
{
    int32_t status = 0;
    QString fileName = m_strFrontImageFolder + TYLUN_QSTR_ANSI2UTF8("/fileindex.txt");
    QString prjName = TYLUN_QSTR_UTF82ANSI(ui.lineEdit_ProjectName->text());
    
    if (QString("") == prjName)
    {
        CXGUI_MSGBOX(CXGUI_MSGBOX_NO_PRJNAME);
        return;
    }
    
    status = readImageIndex(IMAGE_FRONT, fileName, m_vecFrontImage);
    if (ERRNO_ESUCCESS != status)
    {
        CXGUI_MSGBOX(CXGUI_MSGBOX_LOAD_INDEX_FILE_FAILED);
        return;
    }

    fileName = m_strMarkImageFolder + TYLUN_QSTR_ANSI2UTF8("/fileindex.txt");
    status = readImageIndex(IMAGE_MARK, fileName, m_vecMarkImage);
    if (ERRNO_ESUCCESS != status)
    {
        CXGUI_MSGBOX(CXGUI_MSGBOX_LOAD_INDEX_FILE_FAILED);
        return;
    }

    status = savePrjSet(std::string(prjName.toStdString().c_str()));
    if (ERRNO_ESUCCESS != status)
    {
        LOG_MsgError("savePrjSet failed, status:%d", status);
        return;
    }
    
    accept();
    return;
}

void CxPrjDialog::OnCancel()
{
    reject();
    return;
}

void CxPrjDialog::show()
{
    for (std::vector<CxImageAttr>::iterator it = m_vecFrontImage.begin(); it != m_vecFrontImage.end(); it++)
    {
        it->show();
    }
    
    for (std::vector<CxImageAttr>::iterator it = m_vecMarkImage.begin(); it != m_vecMarkImage.end(); it++)
    {
        it->show();
    }

    LOG_MsgDebug("strFrontImageFolder : %s", TYLUN_QSTR_UTF82ANSI(m_strFrontImageFolder));
    LOG_MsgDebug("strMarkImageFolder  : %s", TYLUN_QSTR_UTF82ANSI(m_strMarkImageFolder));
    LOG_MsgDebug("strOutputFolder     : %s", TYLUN_QSTR_UTF82ANSI(m_strOutputFolder));
    LOG_MsgDebug("strPrjFolder        : %s", TYLUN_QSTR_UTF82ANSI(m_strPrjFolder));
    
    return;
}

int32_t CxPrjDialog::parseImageIndex(char* buff, CxImageAttr& ia)
{
    char* ptr = buff;
    char* ptrinit = buff;
    char* ptrend = buff + strlen(buff);
    int32_t fields = 0;
    
    while (ptr < ptrend)
    {
        if ('-' == *ptr && '>' == *(ptr + 1))
        {
            *ptr = '\0';
            ia.setLoadCode(std::string(ptrinit));
            
            *ptr = '-';
            ptr += 2;
            ptrinit = ptr;

            fields++;
            break;
        }
        
        ptr++;
    }

    while (ptr < ptrend)
    {
        if ('+' == *ptr)
        {
            *ptr = '\0';
            ia.setPile(atoi(ptrinit));
            
            *ptr = '+';
            ptr += 1;
            ptrinit = ptr;

            fields++;
            break;
        }
        
        ptr++;
    }

    while (ptr < ptrend)
    {
        if ('-' == *ptr && '>' == *(ptr + 1))
        {
            *ptr = '\0';
            ia.setPileOffset(atoi(ptrinit));
            
            *ptr = '-';
            ptr += 2;
            ptrinit = ptr;

            fields++;
            break;
        }
        
        ptr++;
    }

    while (ptr < ptrend)
    {
        if ('-' == *ptr && '>' == *(ptr + 1))
        {
            *ptr = '\0';
            ia.setNo(std::string(ptrinit));
            
            *ptr = '-';
            ptr += 2;
            ptrinit = ptr;

            fields++;
            break;
        }
        
        ptr++;
    }

    if (ptr < ptrend)
    {
        fields++;
        ia.setFileName(std::string(ptrinit));
    }

#ifdef TYLUN_DEBUG
    ia.show();
#endif
    
    return (5 == fields)? ERRNO_ESUCCESS : ERRNO_ENOENT;
}

int32_t CxPrjDialog::readImageIndex(IMAGE_TYPE_E iat, QString& fileName, std::vector<CxImageAttr>& vecImage)
{
    FILE* fp = NULL;
    char buff[1024] = {0};
    size_t len = 0;
    char* data = NULL;
    int32_t nr = 0;
    char c = 0;
    int32_t status = 0;
    int32_t offset = 0;
    
    LOG_MsgTrace("readFrontImageIndex, fileName:%s", QString(TYLUN_QSTR_UTF82ANSI(fileName)).toStdString().c_str());

    vecImage.clear();
    
    fp = fopen(QString(TYLUN_QSTR_UTF82ANSI(fileName)).toStdString().c_str(), "r");
    if (NULL == fp)
    {
        LOG_MsgError("fopen %s failed, errno:%d", QString(TYLUN_QSTR_UTF82ANSI(fileName)).toStdString().c_str(), errno);
        return ERRNO_EIO;
    }

    offset = TYLUN_DIM(buff);
    for (;;)
    {
        data = NULL;
        TYLUN_MEMSET(buff, 0, offset);
        
        data = fgets(buff, TYLUN_DIM(buff), fp);
        if (NULL == data)
        {
            break;
        }

        len = strlen(data);
        if (len < 1)
        {
            continue;
        }

        offset = len;
        if ('#' == *buff)
        {
            continue;
        }
        
        data += strlen(data) - 1;
        while (data >= buff)
        {
            c = *data;
            if ('\n' != c && '\r' != c && 0xa != c)
            {
                break;
            }

            *data = '\0';
            data--;
        }

        CxImageAttr ia;
        ia.setImageType(iat);
        status = parseImageIndex(buff, ia);
        if (ERRNO_ESUCCESS != status)
        {
            LOG_MsgWarn("parseImageIndex failed, fileName:%s, status:%d, buff:\"%s\"",
                fileName.toStdString().c_str(), status, buff);
            continue;
        }

        LOG_MsgTrace("%s", buff);
        
        if (IMAGE_FRONT == iat)
        {
            ia.setAbsPath(
                std::string(TYLUN_QSTR_UTF82ANSI(m_strFrontImageFolder))
                + std::string("/") + ia.getNo() + std::string("/") + ia.getFileName());
        }
        else
        {
            ia.setAbsPath(
                std::string(TYLUN_QSTR_UTF82ANSI(m_strMarkImageFolder))
                + std::string("/") + ia.getNo() + std::string("/") + ia.getFileName());
        }
        
        vecImage.push_back(ia);
        nr++;
    }

    (void)fclose(fp);
    fp = NULL;

    LOG_MsgDebug("vecImage.size:%d, nr:%d", vecImage.size(), nr);
    return (nr)? ERRNO_ESUCCESS : ERRNO_ENOENT;
}

int32_t CxPrjDialog::getImageNames(std::vector<std::string>& vecFrontImagePaths,
    std::vector<std::string>& vecMarkImagePaths)
{
    int32_t szFront = m_vecFrontImage.size();
    int32_t szMark = m_vecMarkImage.size();
    int32_t flag = 0;
    int32_t i = 0;

    vecFrontImagePaths.clear();
    vecMarkImagePaths.clear();
    
    if (szFront < 1 || szMark < 1)
    {
        LOG_MsgError("getImageNames failed, szFront:%d, szMark:%d", szFront, szMark);
        return ERRNO_ENOENT;
    }

    LOG_MsgDebug("getImageNames, szFront:%d, szMark:%d", szFront, szMark);
    
    int32_t pile = m_vecMarkImage[0].getPile();
    int32_t pileOffset = m_vecMarkImage[0].getPileOffset();

    int32_t idx = 0;
#ifdef CHECK_PILE
    for (std::vector<CxImageAttr>::iterator it = m_vecFrontImage.begin(); it != m_vecFrontImage.end(); it++)
    {
        if (pile == it->getPile() && pileOffset == it->getPileOffset())
        {
            flag = 1;
            break;
        }

        idx++;
    }

    if (!flag)
    {
        LOG_MsgError("no MarkImage match, szFront:%d, szMark:%d", szFront, szMark);
        return ERRNO_ENOENT;
    }
#endif

    int32_t nr = 0;
    
    for (; idx < szFront; idx++)
    {
        for (i = 0; i < 5; i++)
        {
            vecFrontImagePaths.push_back(m_vecFrontImage[idx].getAbsPath());
            nr++;

            if (nr == szMark)
            {
                goto next;
            }
        }
    }

next:
    idx = 0;
    for (std::vector<CxImageAttr>::iterator it = m_vecMarkImage.begin(); it != m_vecMarkImage.end(); it++)
    {
        vecMarkImagePaths.push_back(it->getAbsPath());
        idx++;
        if (idx == nr)
        {
            break;
        }
    }

    LOG_MsgDebug("getImageNames success, m_vecFrontImage.size:%d, vecMarkImagePaths.size:%d",
        vecFrontImagePaths.size(), vecMarkImagePaths.size());
    return ERRNO_ESUCCESS;
}

