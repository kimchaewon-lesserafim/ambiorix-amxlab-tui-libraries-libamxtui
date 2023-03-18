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

#if !defined(__AMXTUI_PRIV_H__)
#define __AMXTUI_PRIV_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include <ncurses.h>
#include <amxc/amxc_macros.h>
#include <amxtui/amxtui_types.h>

typedef struct _amxtui_widget_attr {
    uint32_t has_focus : 1;
    uint32_t is_visible : 1;
    uint32_t has_box : 1;
    uint32_t is_modal : 1;
} amxtui_widget_attr_t;

struct _amxtui_widget {
    WINDOW* window;                     // ncurses window
    int32_t width;                      // configured width - exact width needs to be calculated
    int32_t height;                     // configured height - exact hieght needs to be calculated
    amxtui_size_pos_type_t width_type;  // width type - used in calculation of exact width
    amxtui_size_pos_type_t height_type; // hieght type - used in calucalation of exact height
    int32_t x;                          // configured x pos - exact pos needs to be calculated
    int32_t y;                          // configured y pos - exact pos needs to be calculated
    amxtui_size_pos_type_t x_type;      // x pos type - used in calculation of exact x pos
    amxtui_size_pos_type_t y_type;      // y pos type - used in calculation of exact y pos
    amxtui_widget_attr_t attrs;         // widget attributes
    char* title;                        // widget title - can be NULL
    amxc_llist_it_t it;                 // linked list iterator used to add widget to screen, only widgets added to screen are displayed
    amxc_llist_t buttons;               // linked list of buttons, displayed on bottom of widget box
    int32_t active_button;              // current active button, set to -1 if no button active
    amxtui_ctrl_t* ctrl;                // current widget controller
    amxc_var_t* ctrl_data;              // specific controller data for this widget
    int32_t color_pair;                 // color pair index when widget has no focus
    int32_t color_focus_pair;           // color pair index when widget has focus
    int32_t color_data_pair;            // color pair index when widget has no focus
    amxc_llist_t children;              // list of child widgets
};

PRIVATE
void amxtui_screen_disconnect_widget(amxtui_widget_t* widget);

PRIVATE
bool amxtui_widget_handle_ctrl_key(amxtui_widget_t* widget, uint32_t ctrl_key);

PRIVATE
amxc_llist_t* amxtui_screen_children(void);

PRIVATE
bool amxtui_widget_handle_key(amxtui_widget_t* widget, char key);

#ifdef __cplusplus
}
#endif

#endif // __AMXTUI_PRIV_H__
