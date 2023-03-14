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

#if !defined(__AMXTUI_TYPES_H__)
#define __AMXTUI_TYPES_H__

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct _amxtui_ctrl amxtui_ctrl_t;
typedef struct _amxtui_widget amxtui_widget_t;

typedef int (* amxtui_ctrl_type_ctor_fn_t) (amxtui_ctrl_t** ctrl);
typedef int (* amxtui_ctrl_type_dtor_fn_t) (amxtui_ctrl_t** ctrl);

typedef struct _amxtui_ctrl_type {
    amxc_htable_it_t hit;
    amxtui_ctrl_type_ctor_fn_t ctor;
    amxtui_ctrl_type_dtor_fn_t dtor;
} amxtui_ctrl_type_t;

typedef enum _amxtui_size_pos_type {
    amxtui_percentage,
    amxtui_absolute,
    amxtui_alligned,
} amxtui_size_pos_type_t;

typedef enum _amxtui_alligment {
    amxtui_allign_left,
    amxtui_allign_right,
    amxtui_allign_top,
    amxtui_allign_bottom,
    amxtui_allign_center,
} amxtui_alligment_t;

typedef enum _amxtui_print_type {
    amxtui_print_normal,
    amxtui_print_selected
} amxtui_print_type_t;

typedef bool (* amxtui_ctrl_key_fn_t) (amxtui_widget_t* widget,
                                       amxtui_ctrl_t* ctrl,
                                       uint32_t ctrl_key);

typedef bool (* amxtui_key_fn_t) (amxtui_widget_t* widget,
                                  amxtui_ctrl_t* ctrl,
                                  char key);

typedef void (* amxtui_show_fn_t) (const amxtui_widget_t* widget,
                                   amxtui_ctrl_t* ctrl);

typedef amxc_var_t* (* amxtui_get_data_fn_t) (const amxtui_widget_t* widget,
                                              amxtui_ctrl_t* ctrl);

struct _amxtui_ctrl {
    amxtui_ctrl_key_fn_t handle_ctrl_key; // called when ctrl key sequence code is available, can be NULL
    amxtui_key_fn_t handle_key;           // called when key code is a available, can be NULL
    amxtui_show_fn_t show_content;        // called when inner of widget needs to be updated, can be NULL
    amxtui_get_data_fn_t get_data;        // called to get widget specific controller data, can be NULL
    amxp_signal_mngr_t sigmngr;           // the controller signal manager
    amxtui_ctrl_type_t* ctrl_type;        // the controller type
    uint32_t ref;
};

#ifdef __cplusplus
}
#endif

#endif // __AMXTUI_TYPES_H__
