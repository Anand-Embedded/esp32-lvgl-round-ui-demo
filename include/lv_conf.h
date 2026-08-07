/*
 * lv_conf.h — LVGL 8.3.6 config trimmed for an ESP32-S3 round display
 * demo. Only the widgets ui/ui.c actually builds (label, arc, slider,
 * button) are enabled; everything else stays off to keep flash/RAM
 * down, same philosophy as any real embedded LVGL config.
 */

#ifndef LV_CONF_H
#define LV_CONF_H

#define LV_COLOR_DEPTH     16
#define LV_COLOR_16_SWAP   0

#define LV_MEM_CUSTOM      0
#define LV_MEM_SIZE        (64U * 1024U)   /* tune against actual free heap */

#define LV_USE_LOG         0
#define LV_USE_ASSERT_NULL 1

#define LV_TICK_CUSTOM     0

/* ui_events.c formats values with plain libc snprintf (not
 * lv_label_set_text_fmt), so LVGL's own float-in-printf support isn't
 * on the critical path here — left off to keep flash down. */
#define LV_SPRINTF_USE_FLOAT 0

/* Only the widgets this UI actually uses */
#define LV_USE_LABEL       1
#define LV_USE_BTN         1
#define LV_USE_ARC         1
#define LV_USE_SLIDER      1
#define LV_USE_BAR         1   /* LV_USE_SLIDER depends on LV_USE_BAR */
/* LV_USE_IMG is required by LVGL internals (lv_canvas, lv_animimg)
 * even though this UI has no images of its own — leaving it off trips
 * a hard #error in lv_animimg.h. */
#define LV_USE_IMG         1
#define LV_USE_CHART       0
#define LV_USE_TABLE       0
#define LV_USE_SPINNER     0   /* would otherwise pull in extra anim code */

#define LV_FONT_MONTSERRAT_12  1
#define LV_FONT_MONTSERRAT_22  1
#define LV_FONT_DEFAULT       &lv_font_montserrat_12

#endif /* LV_CONF_H */
