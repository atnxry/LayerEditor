#include "cxbitumenqtabpagewidget.h"

static RADIO_BUTTON_INFO_S _bitumen_rb_info_[] =
{
    {
        NULL,
        {
            MARK_ROAD_BITUMEN,
            ROAD_ILL_BITUMEN_CHAP,
            ROAD_ILL_BITUMEN_COLOR_CHAP,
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
            MARK_ROAD_BITUMEN,
            ROAD_ILL_BITUMEN_CRACK_MASSIVE,
            ROAD_ILL_BITUMEN_COLOR_CRACK_MASSIVE,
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
            MARK_ROAD_BITUMEN,
            ROAD_ILL_BITUMEN_CRACK_LONGITUDINAL,
            ROAD_ILL_BITUMEN_COLOR_CRACK_LONGITUDINAL,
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
            MARK_ROAD_BITUMEN,
            ROAD_ILL_BITUMEN_CRACK_TRANSVERSE,
            ROAD_ILL_BITUMEN_COLOR_CRACK_TRANSVERSE,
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
            MARK_ROAD_BITUMEN,
            ROAD_ILL_BITUMEN_CAVE_IN,
            ROAD_ILL_BITUMEN_COLOR_CAVE_IN,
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
            MARK_ROAD_BITUMEN,
            ROAD_ILL_BITUMEN_RUT,
            ROAD_ILL_BITUMEN_COLOR_RUT,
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
            MARK_ROAD_BITUMEN,
            ROAD_ILL_BITUMEN_WAVE_HUGS,
            ROAD_ILL_BITUMEN_COLOR_WAVE_HUGS,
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
            MARK_ROAD_BITUMEN,
            ROAD_ILL_BITUMEN_HOLE,
            ROAD_ILL_BITUMEN_COLOR_HOLE,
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
            MARK_ROAD_BITUMEN,
            ROAD_ILL_BITUMEN_LOOSE,
            ROAD_ILL_BITUMEN_COLOR_LOOSE,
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
            MARK_ROAD_BITUMEN,
            ROAD_ILL_BITUMEN_OIL,
            ROAD_ILL_BITUMEN_COLOR_OIL,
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
            MARK_ROAD_BITUMEN,
            ROAD_ILL_BITUMEN_FIX_LINE,
            ROAD_ILL_BITUMEN_COLOR_FIX_LINE,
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
            MARK_ROAD_BITUMEN,
            ROAD_ILL_BITUMEN_FIX_BLOCK,
            ROAD_ILL_BITUMEN_COLOR_FIX_BLOCK,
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

#define DECLARE_BITUMEN_RADIO_BUTTON() QRadioButton* _bitumen_rb_[] =\
{\
    ui.radioButtonCHAP,\
    ui.radioButtonCRACK_MASSIVE,\
    ui.radioButtonCRACK_LONGITUDINAL,\
    ui.radioButtonCRACK_TRANSVERSE,\
    ui.radioButtonCAVE_IN,\
    ui.radioButtonRUT,\
    ui.radioButtonWAVE_HUGS,\
    ui.radioButtonHOLE,\
    ui.radioButtonLOOSE,\
    ui.radioButtonOIL,\
    ui.radioButtonFIX_LINE,\
    ui.radioButtonFIX_BLOCK,\
    /* TODO: add new item bellow */ \
};

#define INIT_BITUMEN_RADIO_BUTTON(_rb_info_, _slot_fn_) do{\
    DECLARE_BITUMEN_RADIO_BUTTON();\
    int32_t _idx_ = 0;\
    for (_idx_ = 0; _idx_ < sizeof(_rb_info_)/sizeof((_rb_info_)[0]); _idx_++)\
    {\
        (_rb_info_)[_idx_].rb = (void*)_bitumen_rb_[_idx_];\
        QObject::connect((QRadioButton*)(_rb_info_)[_idx_].rb, SIGNAL(clicked()), this, SLOT(_slot_fn_()));\
    }\
}while(0)

#define TURN_ON_GUI_ROAD_BITUMEN_ILL_TYPE(_rb_) do{\
    int _i_ = 0;\
    for (_i_ = 0; _i_ < TYLUN_DIM(_bitumen_rb_info_); _i_++)\
    {\
        if ((_i_) == (_rb_))\
        {\
            ((QRadioButton*)_bitumen_rb_info_[_i_].rb)->setChecked(true);\
            continue;\
        }\
        ((QRadioButton*)_bitumen_rb_info_[_i_].rb)->setChecked(false);\
    }\
}while(0)

#define CHECK_STATUS_GUI_ROAD_BITUMEN_ILL_TYPE(_canvas_, _goto_label_) do{\
    int _i_ = 0;\
    for (_i_ = 0; _i_ < TYLUN_DIM(_bitumen_rb_info_); _i_++)\
    {\
        if (((QRadioButton*)_bitumen_rb_info_[_i_].rb)->isChecked())\
        {\
            (_canvas_).setCanvasPrivate(_bitumen_rb_info_[_i_].cp);\
            goto _goto_label_;\
        }\
    }\
    return;\
}while(0)

CxBitumenQTabPageWidget::CxBitumenQTabPageWidget(QWidget *parent)
    : QWidget(parent)
{
    ui.setupUi(this);

    int32_t status = init();
    if (ERRNO_ESUCCESS != status)
    {
        LOG_MsgError("CxBitumenQTabPageWidget::CxBitumenQTabPageWidget init failed, status:%d", status);
        exit(-status);
    }
}

CxBitumenQTabPageWidget::~CxBitumenQTabPageWidget()
{
    deinit();
}

int32_t CxBitumenQTabPageWidget::init()
{
    m_canvas.setMarkRoadType(MARK_ROAD_BITUMEN);
    m_canvas.setRoadIllType(ROAD_ILL_BITUMEN_CHAP);
    
    INIT_BITUMEN_RADIO_BUTTON(_bitumen_rb_info_, OnAckBitumenRoadIllTypeClicked);
    TURN_ON_GUI_ROAD_BITUMEN_ILL_TYPE(m_canvas.getRoadIllType());

    return ERRNO_ESUCCESS;
}

void CxBitumenQTabPageWidget::deinit()
{
    return;
}

void CxBitumenQTabPageWidget::OnAckBitumenRoadIllTypeClicked()
{
    CHECK_STATUS_GUI_ROAD_BITUMEN_ILL_TYPE(m_canvas, next);
next:
    CxCanvas* canvas = new CxCanvas(m_canvas);
    if (NULL == canvas)
    {
        LOG_MsgError("emit notifyBitumenCanvas failed, canvas nil");
        return;
    }

#ifdef TYLUN_DEBUG
    m_canvas.show();
    canvas->show();
#endif

    emit notifyBitumenCanvas(canvas);
    return;
}

void CxBitumenQTabPageWidget::OnAckNotifyBitumenClicked()
{
    TURN_ON_GUI_ROAD_BITUMEN_ILL_TYPE(m_canvas.getRoadIllType());
    OnAckBitumenRoadIllTypeClicked();
    
    return;
}

