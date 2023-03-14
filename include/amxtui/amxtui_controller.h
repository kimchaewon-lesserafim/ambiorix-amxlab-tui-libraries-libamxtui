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

#if !defined(__AMXTUI_CONTROLLER_H__)
#define __AMXTUI_CONTROLLER_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include <amxtui/amxtui_types.h>

#define CTRL_SIG_REDRAW "redraw"
#define CTRL_SIG_BUTTON "button"

int amxtui_ctrl_new(amxtui_ctrl_t** ctrl, const char* type_name);

int amxtui_ctrl_delete(amxtui_ctrl_t** ctrl);

int amxtui_ctrl_init(amxtui_ctrl_t* ctrl,
                     amxtui_show_fn_t show_fn,
                     amxtui_ctrl_key_fn_t ctrl_key_fn,
                     amxtui_key_fn_t key_fn,
                     amxtui_get_data_fn_t data_fn);

int amxtui_ctrl_clean(amxtui_ctrl_t* ctrl);

int amxtui_ctrl_take_reference(amxtui_ctrl_t* ctrl);

const char* amxtui_ctrl_type_name(amxtui_ctrl_t* ctrl);

bool amxtui_ctrl_is_type(amxtui_ctrl_t* ctrl, const char* type_name);

int amxtui_ctrl_add_signal(amxtui_ctrl_t* ctrl, const char* signal);

int amxtui_ctrl_emit_text(amxtui_ctrl_t* ctrl, const char* signal, const char* txt);

int amxtui_ctrl_emit_data(amxtui_ctrl_t* ctrl, const char* signal, const amxc_var_t* data);

int amxtui_ctrl_trigger_data(amxtui_ctrl_t* ctrl, const char* signal, const amxc_var_t* data);

/* SUPPORTED DEFAULT CONTROLLER SIGNALS

  - redraw - no data - emitted when widget(s) needs to be redrawn, when controller is set on widget
                       the widget automatically connect to this signal, and disconnects from previous
                       controller (if any)
  - button - string button name - emitted by widget when button is selected (enter is pressed when button is active)
*/

#ifdef __cplusplus
}
#endif

#endif // __AMXTUI_CONTROLLER_H__

