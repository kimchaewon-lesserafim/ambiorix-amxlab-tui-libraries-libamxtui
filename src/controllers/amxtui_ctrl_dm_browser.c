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
#include <amxtui/ctrl/amxtui_ctrl_dm_browser.h>

#define CTRL_NAME        "dm-browser"

typedef struct _amxtui_ctrl_dm_browser {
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
            name = amxc_var_key(item);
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

static void amxtui_ctrl_dm_sel_changed(UNUSED const char* const sig_name,
                                       const amxc_var_t* const data,
                                       void* const priv) {
    amxtui_ctrl_dm_browser_t* dmbctrl = (amxtui_ctrl_dm_browser_t*) priv;
    amxtui_tree_node_t* node = amxtui_ctrl_tb_get_node(&dmbctrl->ctrl, data);
    amxc_var_t* node_data = NULL;
    amxc_string_t path;

    amxc_string_init(&path, 0);
    amxtui_tree_node_path(node, &path, ".", false);

    node_data = amxtui_tree_node_get_data(node);
    /*
       if(amxtui_tree_node_has_children(node)) {
        if(GET_UINT32(node_data, "type_id") == amxd_object_template) {
            amxtui_dm_update_node_data(node, 1);
        } else {
            amxtui_dm_update_node_data(node, 0);
        }
       }
     */
    // node data could be update, so retrieve again
    node_data = amxtui_tree_node_get_data(node);
    amxtui_ctrl_trigger_text(&dmbctrl->ctrl,
                             CTRL_SIG_DM_SEL_CHANGED,
                             amxc_string_get(&path, 0));
    amxtui_ctrl_emit_data(&dmbctrl->ctrl,
                          CTRL_SIG_DM_OBJECT_INFO,
                          node_data);

    amxc_string_clean(&path);
}

static void amxtui_ctrl_dm_expand_node(UNUSED const char* const sig_name,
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

static bool amxtui_ctrl_dm_handle_ctrl_key(amxtui_widget_t* widget,
                                           amxtui_ctrl_t* ctrl,
                                           uint32_t ctrl_key) {
    bool handled = false;
    amxtui_tree_node_t* node = NULL;

    node = amxtui_tb_widget_get_selected_node(widget);
    when_null(node, exit);

    ctrl = amxtui_ctrl_get_type(ctrl, CTRL_NAME);

    switch(ctrl_key) {
    case amxt_key_right:
        if(!amxtui_tree_node_has_children(node)) {
            amxtui_ctrl_dm_follow_reference(widget, ctrl, node);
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

    amxtui_ctrl_add_signal(&dmbctrl->ctrl, CTRL_SIG_DM_SEL_CHANGED);
    amxtui_ctrl_add_signal(&dmbctrl->ctrl, CTRL_SIG_DM_OBJECT_INFO);

    amxp_slot_connect(&dmbctrl->ctrl.base->sigmngr,
                      CTRL_SIG_TB_SEL_CHANGED,
                      NULL,
                      amxtui_ctrl_dm_sel_changed,
                      dmbctrl);
    amxp_slot_connect(&dmbctrl->ctrl.base->sigmngr,
                      CTRL_SIG_TB_EXPAND,
                      NULL,
                      amxtui_ctrl_dm_expand_node,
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

    when_false(amxc_var_type_of(data) == AMXC_VAR_ID_CSTRING, exit);
    when_null(widget, exit);

    path = GET_CHAR(data, NULL);
    node = amxtui_dm_widget_select(widget, path);
    if(node != NULL) {
        amxtui_ctrl_t* ctrl = NULL;
        amxtui_ctrl_dm_browser_t* dmbctrl = NULL;
        amxc_var_t* node_data = amxtui_tree_node_get_data(node);

        ctrl = amxtui_ctrl_get_type(ctrl, CTRL_NAME);
        dmbctrl = amxc_container_of(ctrl, amxtui_ctrl_dm_browser_t, ctrl);
        /*
           if(amxtui_tree_node_has_children(node)) {
            if(GET_UINT32(node_data, "type_id") == amxd_object_template) {
                amxtui_dm_update_node_data(node, 1);
            } else {
                amxtui_dm_update_node_data(node, 0);
            }
           }
         */
        // node data could be update, so retrieve again
        node_data = amxtui_tree_node_get_data(node);
        /*
           amxtui_ctrl_trigger_text(&dmbctrl->ctrl,
                                CTRL_SIG_DM_SEL_CHANGED,
                                amxc_string_get(&path, 0));
         */
        amxtui_ctrl_emit_data(&dmbctrl->ctrl,
                              CTRL_SIG_DM_OBJECT_INFO,
                              node_data);

        amxtui_widget_redraw(widget);
    }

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
