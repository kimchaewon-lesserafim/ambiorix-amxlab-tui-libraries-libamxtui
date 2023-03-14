 /****************************************************************************
**
** - DISCLAIMER OF WARRANTY -
**
** THIS FILE IS PROVIDED "AS IS" WITHOUT WARRANTY OF ANY KIND, EITHER
** EXPRESSED OR IMPLIED, INCLUDING BUT NOT LIMITED TO, THE IMPLIED
** WARRANTIES OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR
** PURPOSE.
**
** THE ENTIRE RISK AS TO THE QUALITY AND PERFORMANCE OF THE SOURCE
** CODE IS WITH YOU. SHOULD THE SOURCE CODE PROVE DEFECTIVE, YOU
** ASSUME THE COST OF ALL NECESSARY SERVICING, REPAIR OR CORRECTION.
**
** - LIMITATION OF LIABILITY -
**
** IN NO EVENT UNLESS REQUIRED BY APPLICABLE LAW OR AGREED TO IN
** WRITING WILL ANY COPYRIGHT HOLDER, OR ANY OTHER PARTY WHO MODIFIES
** AND/OR DISTRIBUTES THE SOURCE CODE, BE LIABLE TO YOU FOR DAMAGES,
** INCLUDING ANY GENERAL, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES
** ARISING OUT OF THE USE OR INABILITY TO USE THE SOURCE CODE
** (INCLUDING BUT NOT LIMITED TO LOSS OF DATA OR DATA BEING RENDERED
** INACCURATE OR LOSSES SUSTAINED BY YOU OR THIRD PARTIES OR A FAILURE
** OF THE SOURCE CODE TO OPERATE WITH ANY OTHER PROGRAM), EVEN IF SUCH
** HOLDER OR OTHER PARTY HAS BEEN ADVISED OF THE POSSIBILITY OF SUCH
** DAMAGES.
**
****************************************************************************/

#if !defined(__AMXTUI_WIDGET_H__)
#define __AMXTUI_WIDGET_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include <amxtui/amxtui_types.h>

int amxtui_widget_new(amxtui_widget_t** widget, 
                    const char* ctrl_type,
                    int32_t width,
                    amxtui_size_pos_type_t width_type,
                    int32_t height,
                    amxtui_size_pos_type_t height_type);

int amxtui_widget_delete(amxtui_widget_t** widget);

int amxtui_widget_init(amxtui_widget_t* widget, 
                     const char* ctrl_type,
                     int32_t width,
                     amxtui_size_pos_type_t width_type,
                     int32_t height,
                     amxtui_size_pos_type_t height_type);

int amxtui_widget_clean(amxtui_widget_t* widget);

int amxtui_widget_redraw(const amxtui_widget_t *widget);

int amxtui_widget_set_pos(amxtui_widget_t* widget, 
                        int32_t x,
                        amxtui_size_pos_type_t x_type,
                        int32_t y,
                        amxtui_size_pos_type_t y_type);

int amxtui_widget_set_ctrl(amxtui_widget_t* widget, amxtui_ctrl_t* ctrl);

amxtui_ctrl_t* amxtui_widget_get_ctrl(amxtui_widget_t* widget);

int amxtui_widget_set_title(amxtui_widget_t* widget, const char* title);

int amxtui_widget_add_button(amxtui_widget_t* widget, const char* button_txt);

int amxtui_widget_print(const amxtui_widget_t* widget, 
                      int line, 
                      amxtui_alligment_t allign, 
                      amxtui_print_type_t type,
                      const amxc_string_t* txt,
                      size_t str_offset);                      

int amxtui_widget_show_cursor(const amxtui_widget_t* widget, int x, int y);

bool amxtui_widget_has_focus(const amxtui_widget_t* widget);

size_t amxtui_widget_width(const amxtui_widget_t *widget);

size_t amxtui_widget_height(const amxtui_widget_t *widget);

int amxtui_widget_connect(const amxtui_widget_t* source_widget, 
                        amxtui_widget_t* dest_widget, 
                        const char* signal, 
                        amxp_slot_fn_t fn);

amxc_var_t* amxtui_widget_ctrl_data(const amxtui_widget_t* widget);

#ifdef __cplusplus
}
#endif

#endif // __AMXTUI_WIDGET_H__
