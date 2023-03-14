 /****************************************************************************
**
** Copyright (c) 2020 SoftAtHome
**
** Redistribution and use in source and binary forms, with or
** without modification, are permitted provided that the following
** conditions are met:
**
** 1. Redistributions of source code must retain the above copyright
** notice, this list of conditions and the following disclaimer.
**
** 2. Redistributions in binary form must reproduce the above
** copyright notice, this list of conditions and the following
** disclaimer in the documentation and/or other materials provided
** with the distribution.
**
** Subject to the terms and conditions of this license, each
** copyright holder and contributor hereby grants to those receiving
** rights under this license a perpetual, worldwide, non-exclusive,
** no-charge, royalty-free, irrevocable (except for failure to
** satisfy the conditions of this license) patent license to make,
** have made, use, offer to sell, sell, import, and otherwise
** transfer this software, where such license applies only to those
** patent claims, already acquired or hereafter acquired, licensable
** by such copyright holder or contributor that are necessarily
** infringed by:
**
** (a) their Contribution(s) (the licensed copyrights of copyright
** holders and non-copyrightable additions of contributors, in
** source or binary form) alone; or
**
** (b) combination of their Contribution(s) with the work of
** authorship to which such Contribution(s) was added by such
** copyright holder or contributor, if, at the time the Contribution
** is added, such addition causes such combination to be necessarily
** infringed. The patent license shall not apply to any other
** combinations which include the Contribution.
**
** Except as expressly stated above, no rights or licenses from any
** copyright holder or contributor is granted under this license,
** whether expressly, by implication, estoppel or otherwise.
**
** DISCLAIMER
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND
** CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
** INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
** MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
** DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR
** CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
** SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
** LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF
** USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
** AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
** LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
** ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
** POSSIBILITY OF SUCH DAMAGE.
**
****************************************************************************/

#include <amxtui/amxtui.h>
#include <amxtui/ctrl/amxtui_ctrl_list_box.h>

#include "amxtui_priv.h"

#define CTRL_NAME        "list-box"
#define WD_TOP_ITEM      "top"
#define WD_SELECTED_ITEM "selected"

typedef struct _amxtui_ctrl_list_box {
    amxc_array_t items;
    amxtui_ctrl_t ctrl;
} amxtui_ctrl_list_box_t;

static void amxtui_ctrl_list_box_free_item(amxc_array_it_t* it) {
    amxc_string_t* txt = (amxc_string_t*)amxc_array_it_get_data(it);
    amxc_string_delete(&txt);
}

static void amxtui_ctrl_lb_show(const amxtui_widget_t* widget, amxtui_ctrl_t* ctrl) {
    amxtui_ctrl_list_box_t* lbctrl = NULL;    
    amxc_var_t* widget_data = amxtui_widget_ctrl_data(widget);
    amxc_var_t* top_item = GET_ARG(widget_data, WD_TOP_ITEM);
    amxc_var_t* selected_item = GET_ARG(widget_data, WD_SELECTED_ITEM);
    uint32_t top = GET_UINT32(top_item, NULL);
    uint32_t selected = GET_UINT32(selected_item, NULL);
    uint32_t last_index = 0;
    int line = 0;

    lbctrl = amxc_container_of(ctrl, amxtui_ctrl_list_box_t, ctrl);
    if (!amxc_array_is_empty(&lbctrl->items)) {
        last_index = amxc_array_it_index(amxc_array_get_last(&lbctrl->items)) + 1;
    }

    for(uint32_t index = top; index < last_index; index++) {
        amxc_string_t* txt = (amxc_string_t*)amxc_array_get_data_at(&lbctrl->items, index);
        amxtui_print_type_t type = index == selected?amxtui_print_selected:amxtui_print_normal;
        if (amxtui_widget_print(widget, line, amxtui_allign_center, type, txt, 0) != 0) {
            break;
        }
        line++;
    }
}

static bool amxtui_ctrl_lb_handle_ctrl_key(amxtui_widget_t* widget,
                                         amxtui_ctrl_t* ctrl,
                                         uint32_t ctrl_key) {
    amxtui_ctrl_list_box_t* lbctrl = NULL;    
    bool handled = false;
    amxc_var_t* widget_data = amxtui_widget_ctrl_data(widget);
    amxc_var_t* top_item = GET_ARG(widget_data, WD_TOP_ITEM);
    amxc_var_t* selected_item = GET_ARG(widget_data, WD_SELECTED_ITEM);
    uint32_t top = GET_UINT32(top_item, NULL);
    uint32_t selected = GET_UINT32(selected_item, NULL);
    uint32_t last_index = 0;
    size_t height = amxtui_widget_height(widget);

    // an list box that doesn't have focus is not handling any keys
    // when_false(amxtui_widget_has_focus(widget), exit); 

    lbctrl = amxc_container_of(ctrl, amxtui_ctrl_list_box_t, ctrl);
    if (!amxc_array_is_empty(&lbctrl->items)) {
        last_index = amxc_array_it_index(amxc_array_get_last(&lbctrl->items));
    }
    handled = true;

    switch (ctrl_key)
    {
    case amxt_key_newline:
        /*
        amxtui_ctrl_emit(&ibctrl->ctrl, CTRL_SIG_SELECT, amxt_il_text(&ibctrl->il, 0, 0));
        amxt_il_reset(&ibctrl->il);
        */
    break;
    case amxt_key_home:
        selected = 0;
        top = 0;
        break;
    case amxt_key_end:
        selected = last_index;
        if (selected - top > height - 1) {
            top = (selected - height) + 1;
        }
        break;
    case amxt_key_down:
        if (selected < last_index) {
            selected++;
            if (selected - top > height - 1) {
                top++;
            }
        }
        break;
    case amxt_key_up:
        if (selected > 0) {
            selected--;
            if (selected < top) {
                top--;
            }
        }
        break;
    case amxt_key_page_down: {
        selected += height;
        top += height;
        if (selected > last_index) {
            selected = last_index;
            top = last_index - height + 1;
        }
        if (last_index - top < height) {
            top = last_index - height + 1;
        }
    }
    break;
    case amxt_key_page_up: {
        if (selected < height) {
            selected = 0;
            top = 0;
        } else {
            if (top < height) {
                top = 0;
            } else {
                top -= height;
            }
            selected -= height;
        }
    }
    break;
    default:
        handled = false;
        break;
    }

    amxc_var_set(uint32_t, top_item, top);
    amxc_var_set(uint32_t, selected_item, selected);

    if (handled) {
        amxtui_widget_redraw(widget);
    }

//exit:
    return handled;
}

static amxc_var_t* amxtui_ctrl_lb_get_data(UNUSED const amxtui_widget_t* widget,
                                         UNUSED amxtui_ctrl_t* ctrl) {
    amxc_var_t* widget_data = NULL;

    amxc_var_new(&widget_data);
    amxc_var_set_type(widget_data, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(uint32_t, widget_data, WD_TOP_ITEM, 0);
    amxc_var_add_key(uint32_t, widget_data, WD_SELECTED_ITEM, 0);

    return widget_data;
}

static int amxtui_ctrl_new_list_box(amxtui_ctrl_t** ctrl) {
    amxtui_ctrl_list_box_t* lbctrl = NULL;
    when_null(ctrl, exit);

    lbctrl = (amxtui_ctrl_list_box_t*)calloc(1, sizeof(amxtui_ctrl_list_box_t));
    amxc_array_init(&lbctrl->items, 10);

    amxtui_ctrl_init(&lbctrl->ctrl, 
                     amxtui_ctrl_lb_show,
                     amxtui_ctrl_lb_handle_ctrl_key,
                     NULL, 
                     amxtui_ctrl_lb_get_data);

    amxtui_ctrl_add_signal(&lbctrl->ctrl, "selection-changed"); // when selection has changed
    amxtui_ctrl_add_signal(&lbctrl->ctrl, "selected"); // when item was selected (enter pressed)

    *ctrl = &lbctrl->ctrl;
exit:
    return 0;
}

static int amxtui_ctrl_delete_list_box(amxtui_ctrl_t** ctrl) {
    amxtui_ctrl_list_box_t* lbctrl = NULL;
    when_null(ctrl, exit);

    lbctrl = amxc_container_of((*ctrl), amxtui_ctrl_list_box_t, ctrl);
    amxtui_ctrl_clean(&lbctrl->ctrl);
    amxc_array_clean(&lbctrl->items, amxtui_ctrl_list_box_free_item);
    free(lbctrl);

exit:
    return 0;
}

static amxtui_ctrl_type_t amxtui_ctrllist_box = {
    .hit = { NULL, NULL, NULL },
    .ctor = amxtui_ctrl_new_list_box,
    .dtor = amxtui_ctrl_delete_list_box
};

CONSTRUCTOR_LVL(102) static void amxtui_ctrl_types_init(void) {
    amxtui_ctrl_type_register(&amxtui_ctrllist_box, CTRL_NAME);
}

int amxtui_ctrl_list_box_add(amxtui_ctrl_t* ctrl, const char* txt) {
    amxtui_ctrl_list_box_t* lbctrl = NULL;    
    amxc_string_t* str = NULL;
    when_null(ctrl, exit);

    lbctrl = amxc_container_of(ctrl, amxtui_ctrl_list_box_t, ctrl);
    amxc_string_new(&str, 0);
    amxc_string_set(str, txt);

    amxc_array_append_data(&lbctrl->items, str);
exit:
    return 0;
}
