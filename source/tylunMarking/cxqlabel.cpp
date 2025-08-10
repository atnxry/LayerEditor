/*************************************************************************
*Copyright (C), 2023-2030, tanhuang
**************************************************************************
*@文件名称:
*   cxqlabel.c
*@文件描述:
*   自定义QLabel图像控件相关函数接口实现源文件
*   (1).Qt类由VS工具自动添加生成,并生成编码格式为GB2312/936格式的头文件和源
*       文件
*   (2).不能修改VS自动生成的文件编码格式,否则,会导致编译错误!!!!!!!
*@版本信息:
*   v0.1
*@修改历史:
*   1).created by tanhuang, 2023/8/25
*************************************************************************/
#include <QPainter>

#include "cxqlabel.h"

#define CXLABEL_CHECK_MOUSE_PRESS(_st_) (CXQLABEL_MOUSE_INIT == (_st_) || CXQLABEL_MOUSE_RELEASE_1ST == (_st_))
#define CXLABEL_MOUSE_PRESS(_st_, _pt_) do{\
    if (CXQLABEL_MOUSE_INIT == (_st_))\
    {\
        setCursor(Qt::CrossCursor);\
        setMouseState(CXQLABEL_MOUSE_PRESSED_1ST);\
        MARK_OPERA_E __opr = getMarkOperation();\
        emit notifyMarkOperationState(MARK_ACTION_START, __opr);\
        if (MARK_OPERA_CURVE == __opr)\
        {\
            lockContainer();\
            CxMarkLayer* __layer = new CxPolygonMarkLayer();\
            lockCanvas();\
            __layer->setCxCanvas(m_canvas);\
            unlockCanvas();\
            m_markImageLayerContainer.append(__layer);\
            m_imageLayerCurIndex++;\
            unlockContainer();\
            break;\
        }\
        if (MARK_OPERA_RECT == __opr)\
        {\
            QPointF __ltp(_pt_);\
            lockContainer();\
            CxMarkLayer* __layer = new CxRectMarkLayer();\
            lockCanvas();\
            __layer->setCxCanvas(m_canvas);\
            unlockCanvas();\
            m_markImageLayerContainer.append(__layer);\
            m_imageLayerCurIndex++;\
            m_curOprRect.setTopLeft(__ltp);\
            unlockContainer();\
            break;\
        }\
        break;\
    }\
    if (CXQLABEL_MOUSE_RELEASE_1ST == (_st_))\
    {\
        setMouseState(CXQLABEL_MOUSE_PRESSED_2ND);\
        break;\
    }\
}while(0)

#define CXLABEL_CHECK_MOUSE_RELEASE(_st_) (CXQLABEL_MOUSE_PRESSED_1ST == (_st_) || CXQLABEL_MOUSE_PRESSED_2ND == (_st_))
#define CXLABEL_MOUSE_RELEASE(_st_, _pt_) do{\
    if (CXQLABEL_MOUSE_PRESSED_1ST == (_st_))\
    {\
        setMouseState(CXQLABEL_MOUSE_RELEASE_1ST);\
        break;\
    }\
    if (CXQLABEL_MOUSE_PRESSED_2ND == (_st_))\
    {\
        setMouseState(CXQLABEL_MOUSE_RELEASE_2ND);\
        setCursor(Qt::ArrowCursor);\
        MARK_OPERA_E __opr = getMarkOperation();\
        emit notifyMarkOperationState(MARK_ACTION_END, __opr);\
        if (MARK_OPERA_CURVE == __opr)\
        {\
            break;\
        }\
        if (MARK_OPERA_RECT == __opr)\
        {\
            QPointF __rbp(_pt_);\
            m_curOprRect.setBottomRight(__rbp);\
            lockContainer();\
            CxMarkLayer* __layer = NULL;\
            int __status = m_markImageLayerContainer.at(m_imageLayerCurIndex, &__layer);\
            if (ERRNO_ESUCCESS == __status && NULL != __layer && LAYER_RECT == __layer->getLayerType())\
            {\
                QPointF __qlt = m_curOprRect.topLeft();\
                QPointF __qrb = m_curOprRect.bottomRight();\
                CxCanvas __canvas = __layer->getCxCanvas();\
                int32_t __imagePixelWidth = __canvas.getImagePixelWidth();\
                int32_t __imagePixelHeight = __canvas.getImagePixelHeight();\
                double __unitRectWidth = __canvas.getUnitRectWidth();\
                double __unitRectHeight = __canvas.getUnitRectHeight();\
                double __duw = ((width() * 1.0) * __unitRectWidth) / (__imagePixelWidth * 1.0);\
                double __duh = ((height() * 1.0) * __unitRectHeight) / (__imagePixelHeight * 1.0);\
                double __w = abs(__qrb.x() - __qlt.x());\
                double __h = abs(__qrb.y() - __qlt.y());\
                int32_t __nrw = (int32_t)(__w / __duw);\
                int32_t __nrh = (int32_t)(__h / __duh);\
                if (0 == __nrw || 0 == __nrh)\
                {\
                    m_markImageLayerContainer.delete_back();\
                    m_imageLayerCurIndex--;\
                    unlockContainer();\
                    break;\
                }\
                int32_t __xf = (__qlt.x() < __qrb.x())? 1 : -1;\
                int32_t __yf = (__qlt.y() < __qrb.y())? 1 : -1;\
                double __rbx = __qlt.x() + __xf * __duw * (__nrw * 1.0);\
                double __rby = __qlt.y() + __yf * __duh * (__nrh * 1.0);\
                CxGraphPoint __lt(__qlt.x() / (width() * 1.0), __qlt.y() / (height() * 1.0));\
                CxGraphPoint __rb(__rbx / (width() * 1.0), __rby / (height() * 1.0));\
                CxGraphRect __rect(__lt, __rb);\
                __layer->update(0, __rect);\
            }\
            unlockContainer();\
            break;\
        }\
    }\
}while(0)

#define CXLABEL_CHECK_MOUSE_MOVE(_st_) (CXQLABEL_MOUSE_RELEASE_1ST == (_st_))

CxQLabel::CxQLabel(QWidget *parent)
    : QLabel(parent)
{
    init();
    
    ui.setupUi(this);
    setMouseTracking(true); //榧犳爣绉诲埌鎺т欢涓婃椂灏卞彲浠ユ崟鑾峰埌mouseMoveEvent浜嬩欢
}

CxQLabel::~CxQLabel()
{
    deinit();
}

#ifdef CXQLABEL_DEBUG
void CxQLabel::enterEvent(QEvent* ev)
{
    LOG_MsgDebug("CxQLabel::enterEvent");
    QLabel::enterEvent(ev);
}

void CxQLabel::leaveEvent(QEvent* ev)
{
    LOG_MsgDebug("CxQLabel::leaveEvent");
    QLabel::leaveEvent(ev);
}
#endif

void CxQLabel::init()
{
   
    m_containerLock = CreateMutex(NULL, FALSE, NULL);
    m_imageLock = CreateMutex(NULL, FALSE, NULL);
    m_canvasLock = CreateMutex(NULL, FALSE, NULL);
    if (NULL == m_containerLock || NULL== m_imageLock || NULL== m_canvasLock)
    {
        TYLUN_CLOSE_HANDLE(m_containerLock);
        TYLUN_CLOSE_HANDLE(m_imageLock);
        TYLUN_CLOSE_HANDLE(m_canvasLock);
        
        LOG_MsgError("CxQLabel::init CreateMutex failed");
        exit(-ERRNO_EFAULT);
    }
    
    m_curOprRect.setRect(0, 0, 0, 0);
    m_mouse_state = CXQLABEL_MOUSE_INIT;
    m_cxqlabel_type = CXQLABEL_FRONT;
    m_markOperation = MARK_OPERA_UNKNOWN;
    lockContainer();
    m_imageLayerCurIndex = -1;
    m_markImageLayerContainer.truncate();
    unlockContainer();

    OnNotifyCanvas(NULL);
    return;
}

void CxQLabel::deinit()
{
    m_markOperation = MARK_OPERA_UNKNOWN;

    lockContainer();
    m_imageLayerCurIndex = -1;
    m_markImageLayerContainer.clear();
    unlockContainer();
    
    TYLUN_CLOSE_HANDLE(m_containerLock);
    TYLUN_CLOSE_HANDLE(m_imageLock);
    TYLUN_CLOSE_HANDLE(m_canvasLock);
    
    return;
}

void CxQLabel::lockContainer()
{
    (void)WaitForSingleObject(m_containerLock, INFINITE);
    return;
}

void CxQLabel::unlockContainer()
{
    ReleaseMutex(m_containerLock);
    return;
}

void CxQLabel::lockImage()
{
    (void)WaitForSingleObject(m_imageLock, INFINITE);
    return;
}

void CxQLabel::unlockImage()
{
    ReleaseMutex(m_imageLock);
    return;
}

void CxQLabel::lockCanvas()
{
    (void)WaitForSingleObject(m_canvasLock, INFINITE);
    return;
}

void CxQLabel::unlockCanvas()
{
    ReleaseMutex(m_canvasLock);
    return;
}

CXQLABEL_MOUSE_STATE_E CxQLabel::getMouseState()const
{
    return m_mouse_state;
}

void CxQLabel::setMouseState(CXQLABEL_MOUSE_STATE_E state)
{
    if (state != m_mouse_state)
    {
    #ifdef CXQLABEL_DEBUG
        LOG_MsgDebug("CxQLabel MouseState changed from %d to %d", m_mouse_state, state);
    #endif
        m_mouse_state = state;
    }

    return;
}

void CxQLabel::mousePressEvent(QMouseEvent* ev)
{
    CXQLABEL_MOUSE_STATE_E state = getMouseState();

    if (Qt::MiddleButton == ev->button() && CAN_MARK(getMarkOperation()) && m_valid)
    {
        if (!CXLABEL_CHECK_MOUSE_PRESS(state))
        {
            LOG_MsgDebug("ignore CxQLabel mousePressEvent, state:%d", state);
            return;
        }

        QLabel::mousePressEvent(ev);
        CXLABEL_MOUSE_PRESS(state, ev->pos());
        
        return;
    }
    
    return;
}

void CxQLabel::mouseReleaseEvent(QMouseEvent* ev)
{
    CXQLABEL_MOUSE_STATE_E state = getMouseState();

    if (Qt::MiddleButton == ev->button() && CAN_MARK(getMarkOperation()) && m_valid)
    {
        if (!CXLABEL_CHECK_MOUSE_RELEASE(state))
        {
            LOG_MsgDebug("ignore CxQLabel mouseReleaseEvent, state:%d", state);
            return;
        }

        QLabel::mouseReleaseEvent(ev);
        CXLABEL_MOUSE_RELEASE(state, ev->pos());
        OnNotifySaveCurrentImageTmp();
        
        return;
    }

    return;
}

void CxQLabel::mouseMoveEvent(QMouseEvent* ev)
{
    int status = 0;
    CXQLABEL_MOUSE_STATE_E state = getMouseState();
    
    if (!CXLABEL_CHECK_MOUSE_MOVE(state))
    {
        return;
    }

    QLabel::mouseMoveEvent(ev);

    if (CXQLABEL_MARK != m_cxqlabel_type || !m_valid)
    {
        return;
    }

    if (MARK_CURVE(getMarkOperation()))
    {
        QPointF qpoint = ev->posF();
        CxGraphPoint point(qpoint.x() / (width() * 1.0), qpoint.y() / (height() * 1.0));
        CxMarkLayer* layer = NULL;
        lockContainer();
        if (m_imageLayerCurIndex >= 0 && m_imageLayerCurIndex < m_markImageLayerContainer.size())
        {
            int status = m_markImageLayerContainer.at(m_imageLayerCurIndex, &layer);
            if (ERRNO_ESUCCESS == status && NULL != layer && LAYER_POLYGON == layer->getLayerType())
            {
                layer->append(point);
            }
        }
        unlockContainer();
        
        repaint();
        return;
    }

    if (MARK_RECT(getMarkOperation()))
    {
        QPointF ltp(ev->pos());
        m_curOprRect.setBottomRight(ltp);

        CxMarkLayer* layer = NULL;
        lockContainer();
        if (m_imageLayerCurIndex >= 0 && m_imageLayerCurIndex < m_markImageLayerContainer.size())
        {
            status = m_markImageLayerContainer.at(m_imageLayerCurIndex, &layer);
            if (ERRNO_ESUCCESS == status && NULL != layer && LAYER_RECT == layer->getLayerType())
            {
                QPointF qlt = m_curOprRect.topLeft();
                QPointF qrb = m_curOprRect.bottomRight();
                
                CxGraphPoint lt(qlt.x() / (width() * 1.0), qlt.y() / (height() * 1.0));
                CxGraphPoint rb(qrb.x() / (width() * 1.0), qrb.y() / (height() * 1.0));
                CxGraphRect rect(lt, rb);
                
                if (!layer->size())
                {
                    layer->append(rect);
                }
                else
                {
                    layer->update(0, rect);
                }
            }
        }
        unlockContainer();
        
        repaint();
        return;
    }
    
    return;
}

void CxQLabel::paintEvent(QPaintEvent* ev)
{
    int32_t status = 0;

    QPainter painter(this);
    int32_t ui_width = width();
    int32_t ui_height = height();

    lockImage();
    painter.drawImage(QRect(0, 0, ui_width, ui_height), m_image);
    unlockImage();
    
    int32_t idx = 0;

    lockContainer();
    for (idx = 0; idx < m_markImageLayerContainer.size(); idx++)
    {
        CxMarkLayer* layer = NULL;
        status = m_markImageLayerContainer.at(idx, &layer);
        if (ERRNO_ESUCCESS != status || NULL == layer)
        {
            LOG_MsgError("CxQLabel::paintEvent get layer failed, idx:%d, status:%d, layer:%p",
                idx, status, layer);
            continue;
        }

        int32_t jdx = 0;
        
        if (LAYER_POLYGON == layer->getLayerType())
        {
            CxCanvas canvas = layer->getCxCanvas();
            uint32_t color = canvas.getColor();
            int32_t drawPenWidth = canvas.getDrawPenWidth();
            
            m_penDrawLine.setColor(QColor(COLOR_R(color), COLOR_G(color), COLOR_B(color)));
            m_penDrawLine.setWidth(drawPenWidth);
            
            painter.setPen(m_penDrawLine);
            QVector<QPointF> vecPf;
            vecPf.clear();

            QPointF pf;
            uint8_t rcd = 0;
            
            for (jdx = 0; jdx < layer->size() - 1; jdx++)
            {
                CxGraphPoint point1;
                CxGraphPoint point2;
                
                (void)layer->at(jdx, point1);
                (void)layer->at(jdx + 1, point2);
                
                QPointF p1(point1.getPosX() * (width() * 1.0), point1.getPosY() * (height() * 1.0));
                QPointF p2(point2.getPosX() * (width() * 1.0), point2.getPosY() * (height() * 1.0));
                vecPf.push_back(p1);
                vecPf.push_back(p2);

                if (!rcd)
                {
                    pf.setX(point1.getPosX() * (width() * 1.0));
                    pf.setY(point1.getPosY() * (height() * 1.0));
                    rcd = 1;
                }
            }

            QPolygonF pg(vecPf);
            painter.drawPolyline(pg);

            //鏄剧ず鐥呭绫诲瀷鏂囧瓧
            {
                FONT_ROAD_ILL_BITUMEN_ARRAY();
                FONT_ROAD_ILL_CEMENT_ARRAY();

                MARK_ROAD_TYPE_E roadtype = canvas.getMarkRoadType();
                ROAD_ILL_TYPE_E illtype = canvas.getRoadIllType();
                
                if (MARK_ROAD_BITUMEN == roadtype)
                {
                    painter.drawText(pf, QString(TYLUN_QSTR_ANSI2UTF8(__font_road_ill_bitumen_array[illtype])));
                }
                else if (MARK_ROAD_CEMENT == roadtype)
                {
                    painter.drawText(pf, QString(TYLUN_QSTR_ANSI2UTF8(__font_road_ill_cement_array[illtype])));
                }
            }
            
            continue;
        }

        if (LAYER_RECT == layer->getLayerType())
        {
            CxCanvas canvas = layer->getCxCanvas();
            uint32_t color = canvas.getColor();
            int32_t imagePixelWidth = canvas.getImagePixelWidth();
            int32_t imagePixelHeight = canvas.getImagePixelHeight();
            double unitRectWidth = canvas.getUnitRectWidth();
            double unitRectHeight = canvas.getUnitRectHeight();
            int32_t drawPenWidth = canvas.getDrawPenWidth();
            
            m_penDrawLine.setColor(QColor(COLOR_R(color), COLOR_G(color), COLOR_B(color)));
            m_penDrawLine.setWidth(drawPenWidth);
            painter.setPen(m_penDrawLine);

            QPointF pf;
            uint8_t rcd = 0;
            
            for (jdx = 0; jdx < layer->size(); jdx++)
            {
                CxGraphRect rect;
                
                status = layer->at(jdx, rect);
                if (ERRNO_ESUCCESS != status)
                {
                    LOG_MsgError("drawRect layer %d failed, status:%d", jdx, status);
                    continue;
                }

                CxGraphPoint lt;
                CxGraphPoint rb;
                (void)rect.getLTRB(lt, rb);

                double __duw = (unitRectWidth) / (imagePixelWidth * 1.0);
                double __duh = (unitRectHeight) / (imagePixelHeight * 1.0);
                double __w = abs(rb.getPosX() - lt.getPosX());
                double __h = abs(rb.getPosY() - lt.getPosY());
                int32_t __nrw = (int32_t)(__w / __duw);
                int32_t __nrh = (int32_t)(__h / __duh);
                int32_t __i = 0;
                int32_t __j = 0;
                int32_t __xf = (lt.getPosX() < rb.getPosX())? 1 : -1;
                int32_t __yf = (lt.getPosY() < rb.getPosY())? 1 : -1;
                
            #ifdef TYLUN_DEBUG
                LOG_MsgDebug(" ");
                LOG_MsgDebug("__duw:%f, __duh:%f", __duw, __duh);
                LOG_MsgDebug("__w:%f, __h:%f", __w, __h);
                LOG_MsgDebug("__nrw:%d, __nrh:%d", __nrw, __nrh);
            #endif
                for (__j = 0; __j < __nrh; __j++)
                {
                    for (__i = 0; __i < __nrw; __i++)
                    {
                        double __ltx = (lt.getPosX() + __i * __duw * __xf) * (width() * 1.0);
                        double __lty = (lt.getPosY() + __j * __duh * __yf) * (height() * 1.0);
                        double __rbx = (lt.getPosX() + (__i + 1) * __duw * __xf) * (width() * 1.0);
                        double __rby = (lt.getPosY() + (__j + 1) * __duh * __yf) * (height() * 1.0);
                        
                        QRectF qrect;
                        qrect.setTopLeft(QPointF(__ltx, __lty));
                        qrect.setBottomRight(QPointF(__rbx, __rby));
                        painter.drawRect(qrect);

                        if (!rcd)
                        {
                            pf.setX(__ltx);
                            pf.setY(__lty);
                            rcd = 1;
                        }
                    }
                }
            }

            //鏄剧ず鐥呭绫诲瀷鏂囧瓧
            {
                FONT_ROAD_ILL_BITUMEN_ARRAY();
                FONT_ROAD_ILL_CEMENT_ARRAY();

                MARK_ROAD_TYPE_E roadtype = canvas.getMarkRoadType();
                ROAD_ILL_TYPE_E illtype = canvas.getRoadIllType();
                
                if (MARK_ROAD_BITUMEN == roadtype)
                {
                    painter.drawText(pf, QString(TYLUN_QSTR_ANSI2UTF8(__font_road_ill_bitumen_array[illtype])));
                }
                else if (MARK_ROAD_CEMENT == roadtype)
                {
                    painter.drawText(pf, QString(TYLUN_QSTR_ANSI2UTF8(__font_road_ill_cement_array[illtype])));
                }
            }
            
            continue;
        }

        //TODO: others
        
    }
    unlockContainer();
    
    QLabel::paintEvent(ev);
    return;
}

void CxQLabel::setImageNil(QImage& image)
{
    lockImage();
    m_image = image;
    m_valid = 0;
    unlockImage();

    lockContainer();
    m_markImageLayerContainer.clear();
    unlockContainer();
    
    update();
    return;
}

void CxQLabel::OnNotifyUpdateImageFront(CxMarkImage* frontImage)
{
    QImage* qImage = NULL;

    m_cxqlabel_type = CXQLABEL_FRONT;
    if (NULL == frontImage)
    {
        LOG_MsgWarn("CxQLabel::OnNotifyUpdateImageFront nil");
        goto ack;
    }

    qImage = frontImage->image();
    if (NULL != qImage)
    {
        lockImage();
        m_image = *qImage;
        unlockImage();
        
        LOG_MsgDebug("tylunMarking::OnNotifyUpdateImageFront success, frontImage:%p, qImage:%p",
            frontImage, qImage);
        goto ack;
    }

ack:
    
    emit ackUpdateImageFront(frontImage);
    repaint();
    
    LOG_MsgDebug("tylunMarking::OnNotifyUpdateImageFront qImage nil, frontImage:%p", frontImage);
    return;
}

void CxQLabel::OnNotifyUpdateImageMark(CxMarkImage* markImage, CxMarkLayerContainer* layerContainer)
{
    QImage* qImage = NULL;
    int32_t savedImagePixelWidth = 0;
    int32_t savedImagePixelHeight = 0;
    std::string savedImageFileName;
    int32_t saveImage = 0;
    
    LOG_MsgDebug("tylunMarking::OnNotifyUpdateImageMark");
    LOG_MsgDebug("markImage           : %p", markImage);
    LOG_MsgDebug("layerContainer      : %p", layerContainer);

    std::string pathNameMd5;

    lockImage();
    int status = m_markImage.getPathNameMd5(pathNameMd5);
    if (ERRNO_ESUCCESS == status)
    {
        savedImageFileName = m_markImage.getName();
        savedImagePixelWidth = m_image.width();
        savedImagePixelHeight = m_image.height();
        saveImage = 1;
        
        LOG_MsgDebug("getImageWidthHeight success, savedImagePixelWidth:%d, savedImagePixelHeight:%d",
            savedImagePixelWidth, savedImagePixelHeight);
    }
    unlockImage();
    
    m_cxqlabel_type = CXQLABEL_MARK;
    if (NULL != markImage)
    {
        LOG_MsgDebug("Path                : %s", markImage->getPath().c_str());
        LOG_MsgDebug("Name                : %s", markImage->getName().c_str());
    
        qImage = markImage->image();
        if (NULL == qImage)
        {
            LOG_MsgDebug("tylunMarking::OnNotifyUpdateImageMark qImage nil, markImage:%p", markImage);
            goto next;
        }

        lockImage();
        m_image = *qImage;
        m_markImage = *markImage;
        m_valid = 1;
        
        m_canvas.setImagePixelWidth(m_image.width());
        m_canvas.setImagePixelHeight(m_image.height());
        setImagePixelWidth(m_canvas.getImagePixelWidth());
        setImagePixelHeight(m_canvas.getImagePixelHeight());
        
        unlockImage();
        
        LOG_MsgDebug("tylunMarking::OnNotifyUpdateImageMark qImage success, markImage:%p, qImage:%p",
            markImage, qImage);
    }

next:
    lockContainer();
    if (saveImage)
    {
        m_markImageLayerContainer.save(savedImagePixelWidth, savedImagePixelHeight,
            savedImageFileName, pathNameMd5);
    }
    
    m_markImageLayerContainer.clear();
    m_imageLayerCurIndex = -1;
    
    if (NULL == layerContainer)
    {
        LOG_MsgDebug("tylunMarking::OnNotifyUpdateImageMark layerContainer nil");
        goto ack;
    }

    m_markImageLayerContainer = *layerContainer;

    int size = m_markImageLayerContainer.size();
    m_imageLayerCurIndex = (size > 0)? size - 1 : -1;
    
    LOG_MsgDebug("tylunMarking::OnNotifyUpdateImageMark layerContainer success, layerContainer:%p",
        layerContainer);

ack:
    unlockContainer();
    
    emit ackUpdateImageMark(markImage, layerContainer);
    repaint();
    
    return;
}

void CxQLabel::OnNotifySaveCurrentImageTmp()
{
    int32_t savedImagePixelWidth = 0;
    int32_t savedImagePixelHeight = 0;
    std::string savedImageFileName;
    int32_t saveImage = 0;
    std::string pathNameMd5;

    lockImage();
    int status = m_markImage.getPathNameMd5(pathNameMd5);
    if (ERRNO_ESUCCESS != status)
    {
        unlockImage();
        LOG_MsgError("OnNotifySaveCurrentImage failed, status:%d", status);
        return;
    }

    savedImageFileName = m_markImage.getName();
    savedImagePixelWidth = m_image.width();
    savedImagePixelHeight = m_image.height();
    unlockImage();
    
    lockContainer();
    status = m_markImageLayerContainer.save(savedImagePixelWidth, savedImagePixelHeight,
        savedImageFileName, pathNameMd5, 0);
    unlockContainer();

    LOG_MsgDebug("OnNotifySaveCurrentImageTmp finish, savedImagePixelWidth:%d, savedImagePixelHeight:%d, status:%d",
        savedImagePixelWidth, savedImagePixelHeight, status);
    
    return;
}

void CxQLabel::OnNotifySaveCurrentImage()
{
    int32_t savedImagePixelWidth = 0;
    int32_t savedImagePixelHeight = 0;
    std::string savedImageFileName;
    int32_t saveImage = 0;
    std::string pathNameMd5;

    lockImage();
    int status = m_markImage.getPathNameMd5(pathNameMd5);
    if (ERRNO_ESUCCESS != status)
    {
        unlockImage();
        LOG_MsgError("OnNotifySaveCurrentImage failed, status:%d", status);
        return;
    }

    savedImageFileName = m_markImage.getName();
    savedImagePixelWidth = m_image.width();
    savedImagePixelHeight = m_image.height();
    unlockImage();
    
    lockContainer();
    status = m_markImageLayerContainer.save(savedImagePixelWidth, savedImagePixelHeight,
        savedImageFileName, pathNameMd5, SAVE_XML_DATA_OUTPUT);
    unlockContainer();

    emit ackSaveCurrentImage(status);
    
    LOG_MsgDebug("OnNotifySaveCurrentImage finish, savedImagePixelWidth:%d, savedImagePixelHeight:%d, status:%d",
        savedImagePixelWidth, savedImagePixelHeight, status);
    
    return;
}

void CxQLabel::OnNotifyCanvas(CxCanvas* canvas)
{
    lockCanvas();
    if (NULL != canvas)
    {
        m_canvas = *canvas;
    }

    setImagePixelWidth(m_canvas.getImagePixelWidth());
    setImagePixelHeight(m_canvas.getImagePixelHeight());
    setUnitRectWidth(m_canvas.getUnitRectWidth());
    setUnitRectHeight(m_canvas.getUnitRectHeight());
    setDrawPenWidth(m_canvas.getDrawPenWidth());
    setMarkOperation(m_canvas.getOper());
    
    unlockCanvas();

#ifdef TYLUN_DEBUG
    m_canvas.show();
#endif
    
    TYLUN_DELETE(canvas);
    return;
}

int CxQLabel::setMarkOperation(MARK_OPERA_E markOperation)
{
    CXQLABEL_MOUSE_STATE_E state = getMouseState();
    if (CXQLABEL_MOUSE_INIT != state)
    {
        LOG_MsgWarn("set markOperation failed, state:%d", state);
        return ERRNO_EACCES;
    }
    
    if (markOperation != m_markOperation)
    {
        LOG_MsgDebug("set markOperation from %d to %d, state:%d", m_markOperation, markOperation, state);
        
        m_markOperation = markOperation;
        return ERRNO_ESUCCESS;
    }
    
    return ERRNO_ESUCCESS;
}

MARK_OPERA_E CxQLabel::getMarkOperation()
{
    lockCanvas();
    MARK_OPERA_E markOperation = m_markOperation;
    unlockCanvas();
    
    return markOperation;
}

void CxQLabel::setImagePixelWidth(int32_t imagePixelWidth)
{
    if (m_imagePixelWidth != imagePixelWidth)
    {
        m_imagePixelWidth = imagePixelWidth;
    }
    
    return;
}

void CxQLabel::setImagePixelHeight(int32_t imagePixelHeight)
{
    if (m_imagePixelHeight != imagePixelHeight)
    {
        m_imagePixelHeight = imagePixelHeight;
    }
    
    return;
}

void CxQLabel::setUnitRectWidth(double unitRectWidth)
{
    if (m_unitRectWidth != unitRectWidth)
    {
        m_unitRectWidth = unitRectWidth;
    }
    return;
}

void CxQLabel::setUnitRectHeight(double unitRectHeight)
{
    if (m_unitRectHeight != unitRectHeight)
    {
        m_unitRectHeight = unitRectHeight;
    }
    return;
}

void CxQLabel::setDrawPenWidth(int32_t drawPenWidth)
{
    if (m_drawPenWidth != drawPenWidth)
    {
        m_drawPenWidth = drawPenWidth;
    }
    return;
}

