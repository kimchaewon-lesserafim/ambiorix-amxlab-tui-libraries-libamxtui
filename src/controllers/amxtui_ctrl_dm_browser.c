/****************************************************************************
**
** Copyright (c) 2023 SoftAtHome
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

#include <amxc/amxc.h>

#include <amxp/amxp.h>
#include <amxp/amxp_dir.h>

#include <amxd/amxd_types.h>
#include <amxd/amxd_path.h>

#include <amxb/amxb.h>
#include <amxo/amxo.h>

#include <amxtui/amxtui.h>
#include <amxtui/ctrl/amxtui_ctrl_tree_box.h>
#include <amxtui/ctrl/amxtui_ctrl_input_box.h>
#include <amxtui/ctrl/amxtui_ctrl_variant_viewer.h>
#include <amxtui/ctrl/amxtui_ctrl_dm_browser.h>

#define CTRL_NAME        "dm-browser"

typedef struct _amxtui_ctrl_dm_browser {
    amxtui_widget_t* input_box;
    amxtui_ctrl_t ctrl;
} amxtui_ctrl_dm_browser_t;

typedef struct _scan_data {
    amxtui_ctrl_dm_browser_t* dmbctrl;
    amxtui_tree_node_t* node;
    int refs;
} scan_data_t;

static int amxtui_dm_update_node_data(amxtui_tree_node_t* node, int level);

static void amxtui_ctrl_dm_update_nodes(amxtui_tree_node_t* parent,
                                        amxc_var_t* data,
                                        int level) {
    const char* type_name = amxc_var_key(data);
    when_null(type_name, exit);

    amxc_var_for_each(item, data) {
        amxtui_tree_node_t* node = NULL;
        const char* name = NULL;
        bool children = false;
        if((strcmp(type_name, "objects") == 0) ||
           (strcmp(type_name, "instances") == 0)) {
            name = GET_CHAR(item, NULL);
            children = true;
        } else if(strcmp(type_name, "parameters") == 0) {
            amxc_var_t* value = GET_ARG(item, "value");
            name = amxc_var_key(item);
            amxc_var_cast(value, GET_UINT32(item, "type_id"));
        }
        node = amxtui_tree_node_get(parent, name);
        if(node == NULL) {
            node = amxtui_tree_node_add_node(parent, name, NULL);
            amxtui_tree_node_set_has_children(node, children);
        }
        if(children && (level > 0)) {
            amxtui_dm_update_node_data(node, level - 1);
        }
        if(!children) {
            amxtui_tree_node_set_data(node, item);
        }
    }

exit:
    return;
}

static int amxtui_dm_update_node_data(amxtui_tree_node_t* node, int level) {
    amxc_string_t path;
    amxb_bus_ctx_t* bus_ctx = NULL;
    amxc_var_t tmp;
    amxc_var_t* node_data = amxtui_tree_node_get_data(node);
    int rv = 0;

    amxc_string_init(&path, 0);
    amxtui_tree_node_path(node, &path, ".", false);
    amxc_var_init(&tmp);

    amxc_var_delete(&node_data);
    amxtui_tree_node_set_data(node, NULL);
    bus_ctx = amxb_be_who_has(amxc_string_get(&path, 0));
    when_null(bus_ctx, exit);
    rv = amxb_describe(bus_ctx,
                       amxc_string_get(&path, 0),
                       AMXB_FLAG_PARAMETERS |
                       AMXB_FLAG_OBJECTS |
                       AMXB_FLAG_INSTANCES |
                       AMXB_FLAG_FUNCTIONS,
                       &tmp,
                       10);
    when_failed(rv, exit);

    node_data = GETI_ARG(&tmp, 0);
    amxc_var_take_it(node_data);
    amxtui_tree_node_set_data(node, node_data);

    if(GET_UINT32(node_data, "type_id") == amxd_object_template) {
        amxtui_ctrl_dm_update_nodes(node,
                                    GET_ARG(node_data, "instances"),
                                    level);
    } else {
        amxtui_ctrl_dm_update_nodes(node,
                                    GET_ARG(node_data, "objects"),
                                    level);
        amxtui_ctrl_dm_update_nodes(node,
                                    GET_ARG(node_data, "parameters"),
                                    level);
    }

exit:
    amxc_var_clean(&tmp);
    amxc_string_clean(&path);
    return rv;
}

static void amxtui_dm_fetch_meta_data(UNUSED const amxc_var_t* const data,
                                      void* const priv) {
    amxtui_tree_node_t* node = (amxtui_tree_node_t*) priv;
    amxtui_dm_update_node_data(node, 0);
}

static void amxtui_dm_add_root_object(UNUSED const amxb_bus_ctx_t* bus_ctx,
                                      const amxc_var_t* const data,
                                      void* priv) {
    scan_data_t* scan_data = (scan_data_t*) priv;
    amxd_path_t path;
    char* first = NULL;
    amxtui_tree_node_t* node = NULL;

    if(data == NULL) { // data is NULL when all are available
        scan_data->refs--;
        if(scan_data->refs == 0) {
            amxtui_tree_node_sort(amxtui_ctrl_tb_root(&scan_data->dmbctrl->ctrl));
            amxtui_ctrl_emit_data(&scan_data->dmbctrl->ctrl, CTRL_SIG_REDRAW, NULL);
            free(scan_data);
            goto exit;
        }
    }

    amxd_path_init(&path, NULL);
    amxc_var_for_each(var, data) {
        const char* txt = GET_CHAR(var, NULL);
        if((txt == NULL) || (*txt == 0)) {
            continue;
        }
        amxd_path_setf(&path, false, "%s", txt);
        first = amxd_path_get_first(&path, true);
        first[strlen(first) - 1] = 0;

        node = amxtui_tree_node_get(scan_data->node, first);
        if(node == NULL) {
            node = amxtui_tree_node_add_node(scan_data->node, first, NULL);
            amxtui_tree_node_set_has_children(node, true);
            amxp_sigmngr_deferred_call(NULL, amxtui_dm_fetch_meta_data, NULL, node);
        }

        free(first);
    }

    amxd_path_clean(&path);

exit:
    return;
}

static void amxtui_dm_discover_objects(amxtui_ctrl_dm_browser_t* dmbctrl,
                                       amxo_parser_t* parser) {
    scan_data_t* scan_data = NULL;
    amxc_llist_t* connections = amxo_parser_get_connections(parser);

    scan_data = (scan_data_t*) calloc(1, sizeof(scan_data_t));
    scan_data->dmbctrl = dmbctrl;
    scan_data->node = amxtui_ctrl_tb_root(&dmbctrl->ctrl); // uses top node
    amxc_llist_for_each(it, connections) {
        amxo_connection_t* con = amxc_llist_it_get_data(it, amxo_connection_t, it);
        amxb_bus_ctx_t* bus_ctx = (amxb_bus_ctx_t*) con->priv;
        if(con->type != AMXO_BUS) {
            continue;
        }
        scan_data->refs++;
        amxb_list(bus_ctx,
                  "",
                  AMXB_FLAG_OBJECTS |
                  AMXB_FLAG_INSTANCES |
                  AMXB_FLAG_FIRST_LVL,
                  amxtui_dm_add_root_object,
                  scan_data);
    }
}
static void amxtui_ctrl_dm_select(amxtui_ctrl_dm_browser_t* dmbctrl,
                                  amxtui_tree_node_t* node) {
    amxc_var_t* node_data = NULL;
    when_null(node, exit);
    node_data = amxtui_tree_node_get_data(node);
    if((node_data == NULL) ||
       amxtui_tree_node_has_children(node)) {
        amxtui_dm_update_node_data(node, 0);
        node_data = amxtui_tree_node_get_data(node);
    }

    amxtui_ctrl_emit_data(&dmbctrl->ctrl,
                          CTRL_SIG_DM_OBJECT_INFO,
                          node_data);

exit:
    return;
}

static void amxtui_ctrl_dm_slot_sel_changed(UNUSED const char* const sig_name,
                                            const amxc_var_t* const data,
                                            void* const priv) {
    amxtui_ctrl_dm_browser_t* dmbctrl = (amxtui_ctrl_dm_browser_t*) priv;
    amxtui_tree_node_t* node = amxtui_ctrl_tb_get_node(&dmbctrl->ctrl, data);
    amxc_string_t path;

    amxc_string_init(&path, 0);
    amxtui_tree_node_path(node, &path, ".", false);
    amxtui_ctrl_dm_select(dmbctrl, node);
    amxtui_ctrl_trigger_text(&dmbctrl->ctrl,
                             CTRL_SIG_DM_SEL_CHANGED,
                             amxc_string_get(&path, 0));

    amxc_string_clean(&path);
}

static void amxtui_ctrl_dm_slot_expand_node(UNUSED const char* const sig_name,
                                            const amxc_var_t* const data,
                                            void* const priv) {
    amxtui_ctrl_dm_browser_t* dmbctrl = (amxtui_ctrl_dm_browser_t*) priv;
    amxtui_tree_node_t* node = amxtui_ctrl_tb_get_node(&dmbctrl->ctrl, data);
    amxc_var_t* node_data = amxtui_tree_node_get_data(node);

    if((node_data == NULL) ||
       (GET_UINT32(node_data, "type_id") == amxd_object_template)) {
        amxtui_dm_update_node_data(node, 1);
    } else {
        amxtui_dm_update_node_data(node, 0);
    }
}

static void amxtui_ctrl_dm_follow_reference(amxtui_widget_t* widget,
                                            amxtui_ctrl_t* ctrl,
                                            amxtui_tree_node_t* node) {
    amxtui_ctrl_dm_browser_t* dmbctrl = NULL;
    amxc_var_t* node_data = amxtui_tree_node_get_data(node);
    const char* ref_path = GET_CHAR(node_data, "value");
    amxtui_tree_node_t* ref_node = NULL;
    amxc_llist_t parts;
    amxc_string_t path;
    const char* sep = "";

    amxc_llist_init(&parts);
    amxc_string_init(&path, 0);
    amxc_string_set(&path, ref_path);
    amxc_string_split_to_llist(&path, &parts, '.');

    dmbctrl = amxc_container_of(ctrl, amxtui_ctrl_dm_browser_t, ctrl);

    // TODO:
    // when csv string, ask which reference should be followed
    // provide a list of possible values
    ref_node = amxtui_ctrl_tb_root(ctrl);
    when_null(ref_node, exit);

    amxc_string_reset(&path);
    amxc_llist_for_each(it, &parts) {
        amxc_string_t* part = amxc_string_from_llist_it(it);
        amxtui_tree_node_t* tmp = NULL;
        if(amxc_string_is_empty(part)) {
            break;
        }
        tmp = amxtui_tree_node_get(ref_node, amxc_string_get(part, 0));
        if(tmp == NULL) {
            break;
        }
        ref_node = tmp;
        amxc_string_appendf(&path, "%s%s", sep, amxc_string_get(part, 0));
        amxtui_dm_update_node_data(node, 0);
        amxtui_tb_widget_expand_node(widget, ref_node);
        amxtui_tb_widget_select_node(widget, ref_node);
        amxtui_widget_redraw(widget);
        sep = ".";
    }

    node_data = amxtui_tree_node_get_data(ref_node);
    amxtui_ctrl_emit_text(&dmbctrl->ctrl,
                          CTRL_SIG_DM_SEL_CHANGED,
                          amxc_string_get(&path, 0));
    amxtui_ctrl_emit_data(&dmbctrl->ctrl,
                          CTRL_SIG_DM_OBJECT_INFO,
                          amxtui_tree_node_get_data(ref_node));

exit:
    amxc_string_clean(&path);
    amxc_llist_clean(&parts, amxc_string_list_it_free);
}

static void amxtui_dm_widget_stop_edit(const char* const sig_name,
                                       const amxc_var_t* const data,
                                       void* const priv);

static void amxtui_dm_widget_cancel_edit(UNUSED const char* const sig_name,
                                         UNUSED const amxc_var_t* const data,
                                         void* const priv) {
    amxtui_widget_t* widget = (amxtui_widget_t*) priv;
    amxtui_ctrl_t* ctrl = amxtui_widget_get_ctrl(widget);
    amxtui_ctrl_dm_browser_t* dmbctrl = NULL;

    ctrl = amxtui_ctrl_get_type(ctrl, CTRL_NAME);
    dmbctrl = amxc_container_of(ctrl, amxtui_ctrl_dm_browser_t, ctrl);

    amxtui_screen_hide(dmbctrl->input_box);
    amxtui_screen_set_focus(widget);
    amxp_slot_disconnect_all(amxtui_dm_widget_stop_edit);
    amxp_slot_disconnect_all(amxtui_dm_widget_cancel_edit);

    amxtui_widget_redraw(widget);
}

static void amxtui_dm_widget_stop_edit(const char* const sig_name,
                                       const amxc_var_t* const data,
                                       void* const priv) {
    amxtui_widget_t* widget = (amxtui_widget_t*) priv;
    amxtui_ctrl_t* ctrl = amxtui_widget_get_ctrl(widget);
    amxtui_ctrl_dm_browser_t* dmbctrl = NULL;
    amxtui_tree_node_t* node = amxtui_tb_widget_get_selected_node(widget);
    amxc_var_t* node_data = amxtui_tree_node_get_data(node);
    amxc_string_t path;
    amxc_var_t ret;
    amxb_bus_ctx_t* bus_ctx = NULL;
    amxc_var_t* params = NULL;
    char* str_index = NULL;

    amxc_string_init(&path, 0);
    amxc_var_init(&ret);

    if(strcmp(sig_name, CTRL_SIG_BUTTON) == 0) {
        // if cancel button selected
        if(strcmp(GET_CHAR(data, NULL), "Cancel") == 0) {
            amxtui_dm_widget_cancel_edit(sig_name, data, priv);
            goto exit;
        }
        // when apply button selected, continue
    }

    ctrl = amxtui_ctrl_get_type(ctrl, CTRL_NAME);
    dmbctrl = amxc_container_of(ctrl, amxtui_ctrl_dm_browser_t, ctrl);

    amxtui_screen_hide(dmbctrl->input_box);
    amxtui_screen_set_focus(widget);
    amxp_slot_disconnect_all(amxtui_dm_widget_stop_edit);
    amxp_slot_disconnect_all(amxtui_dm_widget_cancel_edit);

    if(amxtui_tree_node_has_children(node)) {
        // take data from vv ctrl
        amxc_var_t* alias = NULL;
        const char* str_alias = NULL;
        amxtui_tree_node_path(node, &path, ".", false);
        params = amxtui_ctrl_vv_take_data(amxtui_widget_get_ctrl(dmbctrl->input_box));
        // Alias parameters are a special case
        // when not set, let the plug-in choose a value, but never set an empty
        // value for alias parameters
        alias = GET_ARG(params, "Alias");
        str_alias = GET_CHAR(alias, NULL);
        if((str_alias == NULL) || (*str_alias == 0)) {
            amxc_var_delete(&alias);
        }
    } else {
        // take value from ib ctrl
        amxc_var_t* value = NULL;
        node = amxtui_tree_node_parent(node);
        amxtui_tree_node_path(node, &path, ".", false);
        amxc_var_new(&params);
        amxc_var_set_type(params, AMXC_VAR_ID_HTABLE);
        value = amxc_var_add_new_key(params, GET_CHAR(node_data, "name"));
        amxc_var_copy(value, data);
    }

    bus_ctx = amxb_be_who_has(amxc_string_get(&path, 0));
    when_null(bus_ctx, exit);
    if(amxtui_tree_node_has_children(node) &&
       (GET_UINT32(node_data, "type_id") == amxd_object_template)) {
        amxb_add(bus_ctx, amxc_string_get(&path, 0), 0, NULL, params, &ret, 20);
    } else {
        amxb_set(bus_ctx, amxc_string_get(&path, 0), params, &ret, 20);
    }
    amxtui_dm_update_node_data(node, 0);
    str_index = amxc_var_dyncast(cstring_t, GETP_ARG(&ret, "0.index"));
    if(str_index != NULL) {
        node = amxtui_tree_node_get(node, str_index);
        amxtui_dm_update_node_data(node, 0);
    }
    amxtui_widget_redraw(widget);
    free(str_index);

exit:
    amxc_var_delete(&params);
    amxc_var_clean(&ret);
    amxc_string_clean(&path);
    return;
}

static bool amxtui_dm_edit_object(amxtui_ctrl_dm_browser_t* dmbctrl,
                                  amxc_var_t* data) {
    amxtui_ctrl_t* vvctrl = NULL;
    amxc_var_t params;
    uint32_t object_type = GET_UINT32(data, "type_id");
    bool editing = false;

    if((object_type == amxd_object_template) &&
       GETP_BOOL(data, "attributes.read-only")) {
        goto exit;
    }

    amxc_var_init(&params);
    amxc_var_set_type(&params, AMXC_VAR_ID_HTABLE);
    amxc_var_for_each(param, GET_ARG(data, "parameters")) {
        amxc_var_t* value = GET_ARG(param, "value");
        amxc_var_t* input = NULL;
        bool is_read_only = GETP_BOOL(param, "attributes.read-only");

        if(is_read_only) {
            continue;
        }
        input = amxc_var_add_new_key(&params, amxc_var_key(param));
        amxc_var_copy(input, value);
    }
    // creating a controller will also take a reference
    amxtui_ctrl_new(&vvctrl, "variant-viewer");
    // setting a controller to a widget, will take a reference
    amxtui_widget_set_ctrl(dmbctrl->input_box, vvctrl);
    // set parameters
    amxtui_ctrl_vv_set_data(vvctrl, &params);

    if(object_type == amxd_object_template) {
        amxtui_widget_set_title(dmbctrl->input_box, "Add instance");
    } else {
        amxtui_widget_set_title(dmbctrl->input_box, "Set values");
    }
    amxtui_widget_set_color(dmbctrl->input_box, AMXTUI_COLOR_WHITE_BLACK);
    amxtui_widget_set_focus_color(dmbctrl->input_box, AMXTUI_COLOR_GREEN_BLACK);
    amxtui_widget_set_box(dmbctrl->input_box, true);
    amxtui_widget_set_width(dmbctrl->input_box, 75, amxtui_percentage);
    amxtui_widget_set_height(dmbctrl->input_box, 10, amxtui_absolute);
    amxtui_widget_set_pos(dmbctrl->input_box,
                          amxtui_allign_center,
                          amxtui_alligned,
                          amxtui_allign_center,
                          amxtui_alligned);

    // will remove a reference
    amxtui_ctrl_delete(&vvctrl);
    amxc_var_clean(&params);
    editing = true;

exit:
    if(!editing) {
        amxtui_screen_hide(dmbctrl->input_box);
    }
    return editing;
}

static bool amxtui_dm_edit_value(amxtui_ctrl_dm_browser_t* dmbctrl,
                                 amxc_var_t* data,
                                 int line,
                                 int col) {
    amxtui_ctrl_t* ibctrl = NULL;
    amxc_var_t* value = GET_ARG(data, "value");
    char* txt = amxc_var_dyncast(cstring_t, value);
    bool read_only = GETP_BOOL(data, "attributes.read-only");
    bool editing = false;

    when_true(read_only, exit);

    // creating a controller will also take a reference
    amxtui_ctrl_new(&ibctrl, "input-box");
    // setting a controller to a widget, will take a reference
    amxtui_widget_set_ctrl(dmbctrl->input_box, ibctrl);

    amxtui_widget_set_color(dmbctrl->input_box, AMXTUI_COLOR_BLACK_CYAN);
    amxtui_widget_set_focus_color(dmbctrl->input_box, AMXTUI_COLOR_BLACK_CYAN);
    amxtui_widget_set_box(dmbctrl->input_box, false);
    amxtui_widget_set_width(dmbctrl->input_box, 0, amxtui_maximized);
    amxtui_widget_set_height(dmbctrl->input_box, 1, amxtui_absolute);
    amxtui_widget_set_pos(dmbctrl->input_box,
                          col,
                          amxtui_absolute,
                          line,
                          amxtui_absolute);

    amxtui_ctrl_ib_set_text(ibctrl, txt);

    // will remove a reference
    amxtui_ctrl_delete(&ibctrl);
    editing = true;

exit:
    if(!editing) {
        amxtui_screen_hide(dmbctrl->input_box);
    }
    free(txt);
    return editing;
}

static void amxtui_dm_widget_start_edit(amxtui_widget_t* widget,
                                        amxtui_ctrl_dm_browser_t* dmbctrl,
                                        amxtui_tree_node_t* node) {
    int line = amxtui_tb_widget_get_selected_line(widget);
    int col = amxtui_tb_widget_get_selected_data_col(widget);
    amxc_var_t* data = amxtui_tree_node_get_data(node);

    // add edit box widget to this widget
    amxtui_widget_add_widget(widget, dmbctrl->input_box);
    amxtui_screen_show(dmbctrl->input_box);

    if(amxtui_tree_node_has_children(node)) {
        when_false(amxtui_dm_edit_object(dmbctrl, data), exit);
    } else {
        when_false(amxtui_dm_edit_value(dmbctrl, data, line, col), exit);
    }

    amxtui_widget_connect(dmbctrl->input_box,
                          widget,
                          CTRL_SIG_IB_SELECT,
                          amxtui_dm_widget_stop_edit);
    amxtui_widget_connect(dmbctrl->input_box,
                          widget,
                          CTRL_SIG_BUTTON,
                          amxtui_dm_widget_stop_edit);
    amxtui_widget_connect(dmbctrl->input_box,
                          widget,
                          CTRL_SIG_IB_CANCEL,
                          amxtui_dm_widget_cancel_edit);
    amxtui_widget_connect(dmbctrl->input_box,
                          widget,
                          CTRL_SIG_VV_CANCEL,
                          amxtui_dm_widget_cancel_edit);

    amxtui_screen_set_focus(dmbctrl->input_box);

exit:
    return;
}

static void amxtui_dm_widget_delete_instance(amxtui_widget_t* widget,
                                             amxtui_tree_node_t* node) {
    amxc_var_t* node_data = NULL;
    amxtui_tree_node_t* parent = amxtui_tree_node_parent(node);
    amxc_string_t path;
    amxc_var_t ret;
    amxb_bus_ctx_t* bus_ctx = NULL;

    amxc_string_init(&path, 0);
    amxc_var_init(&ret);

    node_data = amxtui_tree_node_get_data(parent);
    when_true(GETP_BOOL(node_data, "attributes.read-only"), exit);
    node_data = amxtui_tree_node_get_data(node);
    amxtui_tree_node_path(parent, &path, ".", false);
    bus_ctx = amxb_be_who_has(amxc_string_get(&path, 0));
    when_null(bus_ctx, exit);
    amxb_del(bus_ctx, amxc_string_get(&path, 0), GET_UINT32(node_data, "index"), NULL, &ret, 20);

    amxtui_tb_widget_select_node(widget, parent);

    amxtui_tree_node_clear(parent);
    amxtui_dm_update_node_data(parent, 1);

exit:
    amxc_string_clean(&path);
    amxc_var_clean(&ret);
    return;
}

static bool amxtui_ctrl_dm_handle_ctrl_key(amxtui_widget_t* widget,
                                           amxtui_ctrl_t* ctrl,
                                           uint32_t ctrl_key) {
    bool handled = false;
    amxtui_tree_node_t* node = NULL;
    amxtui_ctrl_dm_browser_t* dmbctrl = NULL;
    amxc_var_t* node_data = NULL;

    node = amxtui_tb_widget_get_selected_node(widget);
    when_null(node, exit);
    node_data = amxtui_tree_node_get_data(node);

    ctrl = amxtui_ctrl_get_type(ctrl, CTRL_NAME);
    dmbctrl = amxc_container_of(ctrl, amxtui_ctrl_dm_browser_t, ctrl);

    switch(ctrl_key) {
    case amxt_key_right:
        if(!amxtui_tree_node_has_children(node)) {
            amxtui_ctrl_dm_follow_reference(widget, ctrl, node);
            handled = true;
        }
        break;
    case amxt_key_newline:
        amxtui_dm_widget_start_edit(widget, dmbctrl, node);
        handled = true;
        break;
    case amxt_key_insert:
        if(amxtui_tree_node_has_children(node) &&
           (GET_UINT32(node_data, "type_id") == amxd_object_template)) {
            amxtui_dm_widget_start_edit(widget, dmbctrl, node);
        }
        handled = true;
        break;
    case amxt_key_delete:
        if(amxtui_tree_node_has_children(node) &&
           (GET_UINT32(node_data, "type_id") == amxd_object_instance)) {
            amxtui_dm_widget_delete_instance(widget, node);
        }
        break;
    default:
        break;
    }
    when_true(handled, exit);

    ctrl = amxtui_ctrl_get_type(ctrl, "tree-box");
    handled = ctrl->handle_ctrl_key(widget, ctrl, ctrl_key);

exit:
    return handled;
}

static int amxtui_ctrl_new_dm_browser(amxtui_ctrl_t** ctrl) {
    amxtui_ctrl_dm_browser_t* dmbctrl = NULL;
    when_null(ctrl, exit);

    dmbctrl = (amxtui_ctrl_dm_browser_t*) calloc(1, sizeof(amxtui_ctrl_dm_browser_t));
    amxtui_ctrl_inherits(&dmbctrl->ctrl, "tree-box");
    dmbctrl->ctrl.handle_ctrl_key = amxtui_ctrl_dm_handle_ctrl_key;

    // create the helper widget, leave the controller empty
    // depending on the need a new controller is created and set
    // the width and height will be changed on the need
    amxtui_widget_new(&dmbctrl->input_box,
                      NULL,
                      1,
                      amxtui_absolute,
                      1,
                      amxtui_absolute);

    amxtui_widget_set_modal(dmbctrl->input_box, true);
    amxtui_screen_hide(dmbctrl->input_box);
    amxtui_widget_add_button(dmbctrl->input_box, "Apply");
    amxtui_widget_add_button(dmbctrl->input_box, "Cancel");

    amxtui_ctrl_add_signal(&dmbctrl->ctrl, CTRL_SIG_DM_SEL_CHANGED);
    amxtui_ctrl_add_signal(&dmbctrl->ctrl, CTRL_SIG_DM_OBJECT_INFO);

    amxp_slot_connect(&dmbctrl->ctrl.base->sigmngr,
                      CTRL_SIG_TB_SEL_CHANGED,
                      NULL,
                      amxtui_ctrl_dm_slot_sel_changed,
                      dmbctrl);
    amxp_slot_connect(&dmbctrl->ctrl.base->sigmngr,
                      CTRL_SIG_TB_EXPAND,
                      NULL,
                      amxtui_ctrl_dm_slot_expand_node,
                      dmbctrl);

    *ctrl = &dmbctrl->ctrl;

exit:
    return 0;
}

static int amxtui_ctrl_delete_dm_browser(amxtui_ctrl_t** ctrl) {
    amxtui_ctrl_dm_browser_t* dmbctrl = NULL;
    when_null(ctrl, exit);
    when_null(*ctrl, exit);
    when_false(strcmp(amxtui_ctrl_type_name(*ctrl), CTRL_NAME) == 0, exit);

    dmbctrl = amxc_container_of((*ctrl), amxtui_ctrl_dm_browser_t, ctrl);
    amxp_slot_disconnect_with_priv(&dmbctrl->ctrl.base->sigmngr, NULL, dmbctrl);
    amxtui_widget_delete(&dmbctrl->input_box);
    amxtui_ctrl_delete(&dmbctrl->ctrl.base);
    amxtui_ctrl_clean(&dmbctrl->ctrl);
    free(dmbctrl);

exit:
    return 0;
}

static amxtui_ctrl_type_t amxtui_ctrl_dm_browser = {
    .hit = { NULL, NULL, NULL },
    .ctor = amxtui_ctrl_new_dm_browser,
    .dtor = amxtui_ctrl_delete_dm_browser
};

CONSTRUCTOR_LVL(102) static void amxtui_ctrl_types_init(void) {
    amxtui_ctrl_type_register(&amxtui_ctrl_dm_browser, CTRL_NAME);
}

int amxtui_ctrl_dm_load(amxtui_ctrl_t* ctrl, amxo_parser_t* parser) {
    int rv = -1;
    amxtui_ctrl_dm_browser_t* dmbctrl = NULL;

    when_null(ctrl, exit);
    when_null(parser, exit);
    when_false(amxtui_ctrl_is_type(ctrl, CTRL_NAME), exit);

    ctrl = amxtui_ctrl_get_type(ctrl, CTRL_NAME);
    dmbctrl = amxc_container_of(ctrl, amxtui_ctrl_dm_browser_t, ctrl);

    amxtui_dm_discover_objects(dmbctrl, parser);

    rv = 0;
exit:
    return rv;
}

void amxtui_dm_widget_slot_select(UNUSED const char* const sig_name,
                                  const amxc_var_t* const data,
                                  void* const priv) {
    amxtui_widget_t* widget = (amxtui_widget_t*) priv;
    amxtui_tree_node_t* node = NULL;
    const char* path = NULL;
    amxtui_ctrl_t* ctrl = NULL;
    amxtui_ctrl_dm_browser_t* dmbctrl = NULL;

    when_false(amxc_var_type_of(data) == AMXC_VAR_ID_CSTRING, exit);
    when_null(widget, exit);

    path = GET_CHAR(data, NULL);
    node = amxtui_dm_widget_select(widget, path);
    ctrl = amxtui_ctrl_get_type(ctrl, CTRL_NAME);
    dmbctrl = amxc_container_of(ctrl, amxtui_ctrl_dm_browser_t, ctrl);
    amxtui_ctrl_dm_select(dmbctrl, node);

    amxtui_widget_redraw(widget);

exit:
    return;
}

amxtui_tree_node_t* amxtui_dm_widget_select(amxtui_widget_t* widget,
                                            const char* path) {
    amxtui_ctrl_t* ctrl = NULL;
    amxtui_ctrl_dm_browser_t* dmbctrl = NULL;
    amxtui_tree_node_t* selected = NULL;

    when_null(widget, exit);
    ctrl = amxtui_widget_get_ctrl(widget);
    when_null(ctrl, exit);
    when_false(amxtui_ctrl_is_type(ctrl, CTRL_NAME), exit);

    when_failed(amxtui_tb_widget_select_path(widget, path, '.'), exit);

    ctrl = amxtui_ctrl_get_type(ctrl, CTRL_NAME);
    dmbctrl = amxc_container_of(ctrl, amxtui_ctrl_dm_browser_t, ctrl);

    selected = amxtui_tb_widget_get_selected_node(widget);
    amxtui_ctrl_emit_data(&dmbctrl->ctrl,
                          CTRL_SIG_DM_OBJECT_INFO,
                          amxtui_tree_node_get_data(selected));

exit:
    return selected;
}
