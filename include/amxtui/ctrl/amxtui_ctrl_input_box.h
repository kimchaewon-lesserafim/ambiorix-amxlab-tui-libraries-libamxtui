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

#if !defined(__AMXTUI_WIDGET_INPUT_BOX_H__)
#define __AMXTUI_WIDGET_INPUT_BOX_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include <amxtui/amxtui_types.h>

#include <amxt/amxt_il.h>

#define CTRL_SIG_UPDATE "update"
#define CTRL_SIG_SELECT "select"

int amxtui_ctrl_input_box_set_text(amxtui_ctrl_t* ctrl, const char* txt);

void amxtui_ctrl_input_box_slot_set_text(const char* const sig_name,
                                       const amxc_var_t* const data,
                                       void* const priv);

/* SUPPORTED INPUT BOX CONTROLLER SIGNALS

  - update - string - emitted when content of input box has changed
  - select - string - emitted when enter was pressed, the text is the content of
                      the input box, after emitting the signal the content
                      of the input box is reset
*/

#ifdef __cplusplus
}
#endif

#endif // __AMXTUI_WIDGET_INPUT_BOX_H__
