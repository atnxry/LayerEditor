#include "cxcementqtabpagewidget.h"

static RADIO_BUTTON_INFO_S _cement_rb_info_[] =
{
    {
        NULL,
        {
            MARK_ROAD_CEMENT,
            ROAD_ILL_CEMENT_CRACK_LINE,
            ROAD_ILL_CEMENT_COLOR_CRACK_LINE,
            LAYER_POLYGON,
            MARK_OPERA_CURVE,
            CXLABEL_PEN_WIDTH_PIXEL_TEN,
            DEFAULT_IMAGE_PIXEL_WIDTH,
            DEFAULT_IMAGE_PIXEL_HEIGHT,
            CXLABEL_UNIT_RECT_WIDTH,
            CXLABEL_UNIT_RECT_HEIGHT,
        },
    },
    {
        NULL,
        {
            MARK_ROAD_CEMENT,
            ROAD_ILL_CEMENT_CURSHING_PLATES,
            ROAD_ILL_CEMENT_COLOR_CURSHING_PLATES,
            LAYER_RECT,
            MARK_OPERA_RECT,
            CXLABEL_DEFAULT_PEN_WIDTH,
            DEFAULT_IMAGE_PIXEL_WIDTH,
            DEFAULT_IMAGE_PIXEL_HEIGHT,
            CXLABEL_UNIT_RECT_WIDTH,
            CXLABEL_UNIT_RECT_HEIGHT,
        },
    },
    {
        NULL,
        {
            MARK_ROAD_CEMENT,
            ROAD_ILL_CEMENT_PLATE_CORNERS,
            ROAD_ILL_CEMENT_COLOR_PLATE_CORNERS,
            LAYER_RECT,
            MARK_OPERA_RECT,
            CXLABEL_DEFAULT_PEN_WIDTH,
            DEFAULT_IMAGE_PIXEL_WIDTH,
            DEFAULT_IMAGE_PIXEL_HEIGHT,
            CXLABEL_UNIT_RECT_WIDTH,
            CXLABEL_UNIT_RECT_HEIGHT,
        },
    },
    {
        NULL,
        {
            MARK_ROAD_CEMENT,
            ROAD_ILL_CEMENT_MIS_PLACE,
            ROAD_ILL_CEMENT_COLOR_MIS_PLACE,
            LAYER_RECT,
            MARK_OPERA_RECT,
            CXLABEL_DEFAULT_PEN_WIDTH,
            DEFAULT_IMAGE_PIXEL_WIDTH,
            DEFAULT_IMAGE_PIXEL_HEIGHT,
            CXLABEL_UNIT_RECT_WIDTH,
            CXLABEL_UNIT_RECT_HEIGHT,
        },
    },
    {
        NULL,
        {
            MARK_ROAD_CEMENT,
            ROAD_ILL_CEMENT_ARCH,
            ROAD_ILL_CEMENT_COLOR_ARCH,
            LAYER_RECT,
            MARK_OPERA_RECT,
            CXLABEL_DEFAULT_PEN_WIDTH,
            DEFAULT_IMAGE_PIXEL_WIDTH,
            DEFAULT_IMAGE_PIXEL_HEIGHT,
            CXLABEL_UNIT_RECT_WIDTH,
            CXLABEL_UNIT_RECT_HEIGHT,
        },
    },
    {
        NULL,
        {
            MARK_ROAD_CEMENT,
            ROAD_ILL_CEMENT_CORNERS_PEELING,
            ROAD_ILL_CEMENT_COLOR_CORNERS_PEELING,
            LAYER_RECT,
            MARK_OPERA_RECT,
            CXLABEL_DEFAULT_PEN_WIDTH,
            DEFAULT_IMAGE_PIXEL_WIDTH,
            DEFAULT_IMAGE_PIXEL_HEIGHT,
            CXLABEL_UNIT_RECT_WIDTH,
            CXLABEL_UNIT_RECT_HEIGHT,
        },
    },
    {
        NULL,
        {
            MARK_ROAD_CEMENT,
            ROAD_ILL_CEMENT_DAMAGED_SEAM_MATERIAL,
            ROAD_ILL_CEMENT_COLOR_DAMAGED_SEAM_MATERIAL,
            LAYER_RECT,
            MARK_OPERA_RECT,
            CXLABEL_DEFAULT_PEN_WIDTH,
            DEFAULT_IMAGE_PIXEL_WIDTH,
            DEFAULT_IMAGE_PIXEL_HEIGHT,
            CXLABEL_UNIT_RECT_WIDTH,
            CXLABEL_UNIT_RECT_HEIGHT,
        },
    },
    {
        NULL,
        {
            MARK_ROAD_CEMENT,
            ROAD_ILL_CEMENT_POTHOLES,
            ROAD_ILL_CEMENT_COLOR_POTHOLES,
            LAYER_RECT,
            MARK_OPERA_RECT,
            CXLABEL_DEFAULT_PEN_WIDTH,
            DEFAULT_IMAGE_PIXEL_WIDTH,
            DEFAULT_IMAGE_PIXEL_HEIGHT,
            CXLABEL_UNIT_RECT_WIDTH,
            CXLABEL_UNIT_RECT_HEIGHT,
        },
    },
    {
        NULL,
        {
            MARK_ROAD_CEMENT,
            ROAD_ILL_CEMENT_SLURRY,
            ROAD_ILL_CEMENT_COLOR_SLURRY,
            LAYER_RECT,
            MARK_OPERA_RECT,
            CXLABEL_DEFAULT_PEN_WIDTH,
            DEFAULT_IMAGE_PIXEL_WIDTH,
            DEFAULT_IMAGE_PIXEL_HEIGHT,
            CXLABEL_UNIT_RECT_WIDTH,
            CXLABEL_UNIT_RECT_HEIGHT,
        },
    },
    {
        NULL,
        {
            MARK_ROAD_CEMENT,
            ROAD_ILL_CEMENT_BAREFACED,
            ROAD_ILL_CEMENT_COLOR_BAREFACED,
            LAYER_RECT,
            MARK_OPERA_RECT,
            CXLABEL_DEFAULT_PEN_WIDTH,
            DEFAULT_IMAGE_PIXEL_WIDTH,
            DEFAULT_IMAGE_PIXEL_HEIGHT,
            CXLABEL_UNIT_RECT_WIDTH,
            CXLABEL_UNIT_RECT_HEIGHT,
        },
    },
    {
        NULL,
        {
            MARK_ROAD_CEMENT,
            ROAD_ILL_CEMENT_FIX_LINE,
            ROAD_ILL_CEMENT_COLOR_FIX_LINE,
            LAYER_POLYGON,
            MARK_OPERA_CURVE,
            CXLABEL_PEN_WIDTH_PIXEL_TEN,
            DEFAULT_IMAGE_PIXEL_WIDTH,
            DEFAULT_IMAGE_PIXEL_HEIGHT,
            CXLABEL_UNIT_RECT_WIDTH,
            CXLABEL_UNIT_RECT_HEIGHT,
        },
    },
    {
        NULL,
        {
            MARK_ROAD_CEMENT,
            ROAD_ILL_CEMENT_FIX_BLOCK,
            ROAD_ILL_CEMENT_COLOR_FIX_BLOCK,
            LAYER_RECT,
            MARK_OPERA_RECT,
            CXLABEL_DEFAULT_PEN_WIDTH,
            DEFAULT_IMAGE_PIXEL_WIDTH,
            DEFAULT_IMAGE_PIXEL_HEIGHT,
            CXLABEL_UNIT_RECT_WIDTH,
            CXLABEL_UNIT_RECT_HEIGHT,
        },
    },
    
    /* TODO: add new item bellow */
    
};

#define DECLARE_CEMENT_RADIO_BUTTON() QRadioButton* _cement_rb_[] =\
{\
    ui.radioButtonCRACK_LINE,\
    ui.radioButtonCURSHING_PLATES,\
    ui.radioButtonPLATE_CORNERS,\
    ui.radioButtonMIS_PLACE,\
    ui.radioButtonARCH,\
    ui.radioButtonCORNERS_PEELING,\
    ui.radioButtonDAMAGED_SEAM_MATERIAL,\
    ui.radioButtonPOTHOLES,\
    ui.radioButtonSLURRY,\
    ui.radioButtonBAREFACED,\
    ui.radioButtonFIX_LINE,\
    ui.radioButtonFIX_BLOCK,\
    /* TODO: add new item bellow */ \
};

#define INIT_CEMENT_RADIO_BUTTON(_rb_info_, _slot_fn_) do{\
    DECLARE_CEMENT_RADIO_BUTTON();\
    int32_t _idx_ = 0;\
    for (_idx_ = 0; _idx_ < sizeof(_rb_info_)/sizeof((_rb_info_)[0]); _idx_++)\
    {\
        (_rb_info_)[_idx_].rb = (void*)_cement_rb_[_idx_];\
        QObject::connect((QRadioButton*)(_rb_info_)[_idx_].rb, SIGNAL(clicked()), this, SLOT(_slot_fn_()));\
    }\
}while(0)

#define TURN_ON_GUI_ROAD_CEMENT_ILL_TYPE(_rb_) do{\
    int _i_ = 0;\
    for (_i_ = 0; _i_ < TYLUN_DIM(_cement_rb_info_); _i_++)\
    {\
        if ((_i_) == (_rb_))\
        {\
            ((QRadioButton*)_cement_rb_info_[_i_].rb)->setChecked(true);\
            continue;\
        }\
        ((QRadioButton*)_cement_rb_info_[_i_].rb)->setChecked(false);\
    }\
}while(0)

#define CHECK_STATUS_GUI_ROAD_CEMENT_ILL_TYPE(_canvas_, _goto_label_) do{\
    int _i_ = 0;\
    for (_i_ = 0; _i_ < TYLUN_DIM(_cement_rb_info_); _i_++)\
    {\
        if (((QRadioButton*)_cement_rb_info_[_i_].rb)->isChecked())\
        {\
            (_canvas_).setCanvasPrivate(_cement_rb_info_[_i_].cp);\
            goto _goto_label_;\
        }\
    }\
    return;\
}while(0)


CxCementQTabPageWidget::CxCementQTabPageWidget(QWidget *parent)
    : QWidget(parent)
{
    ui.setupUi(this);

    int32_t status = init();
    if (ERRNO_ESUCCESS != status)
    {
        LOG_MsgError("CxCementQTabPageWidget::CxCementQTabPageWidget init failed, status:%d", status);
        exit(-status);
    }
}

CxCementQTabPageWidget::~CxCementQTabPageWidget()
{
    deinit();
}

#define CHECK_ROAD_CEMENT_ILL_TYPE_GUI_ON(_rb_) do{\
    static QRadioButton* _qrb_[] = {\
        ui.radioButtonCRACK_LINE              , \
        ui.radioButtonCURSHING_PLATES         , \
        ui.radioButtonPLATE_CORNERS           , \
        ui.radioButtonMIS_PLACE               , \
        ui.radioButtonARCH                    , \
        ui.radioButtonCORNERS_PEELING         , \
        ui.radioButtonDAMAGED_SEAM_MATERIAL   , \
        ui.radioButtonPOTHOLES                , \
        ui.radioButtonSLURRY                  , \
        ui.radioButtonBAREFACED               , \
        ui.radioButtonFIX_LINE                , \
        ui.radioButtonFIX_BLOCK               , \
    };\
    int _i_ = 0;\
    for (_i_ = 0; _i_ < TYLUN_DIM(_qrb_); _i_++)\
    {\
        if ((_i_) == (_rb_))\
        {\
            _qrb_[_i_]->setChecked(true);\
            continue;\
        }\
        _qrb_[_i_]->setChecked(false);\
    }\
}while(0)

int32_t CxCementQTabPageWidget::init()
{
    m_canvas.setMarkRoadType(MARK_ROAD_CEMENT);
    m_canvas.setRoadIllType(ROAD_ILL_CEMENT_CRACK_LINE);
    
    INIT_CEMENT_RADIO_BUTTON(_cement_rb_info_, OnAckCementRoadIllTypeClicked);
    TURN_ON_GUI_ROAD_CEMENT_ILL_TYPE(m_canvas.getRoadIllType());
    
    return ERRNO_ESUCCESS;
}

void CxCementQTabPageWidget::deinit()
{
    return;
}

void CxCementQTabPageWidget::OnAckCementRoadIllTypeClicked()
{
    CHECK_STATUS_GUI_ROAD_CEMENT_ILL_TYPE(m_canvas, next);
next:
    CxCanvas* canvas = new CxCanvas(m_canvas);
    if (NULL == canvas)
    {
        LOG_MsgError("emit notifyCementCanvas failed, canvas nil");
        return;
    }

#ifdef TYLUN_DEBUG
    m_canvas.show();
    canvas->show();
#endif

    emit notifyCementCanvas(canvas);
    return;
}

void CxCementQTabPageWidget::OnAckNotifyCementClicked()
{
    TURN_ON_GUI_ROAD_CEMENT_ILL_TYPE(m_canvas.getRoadIllType());
    OnAckCementRoadIllTypeClicked();
    
    return;
}

