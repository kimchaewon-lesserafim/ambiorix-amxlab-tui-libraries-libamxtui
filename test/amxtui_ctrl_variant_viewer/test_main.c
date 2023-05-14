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

#include <stdlib.h>
#include <setjmp.h>
#include <stdarg.h>
#include <cmocka.h>

#include "test_amxtui_ctrl_variant_viewer.h"

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_amxtui_ctrl_variant_viewer_create),
        cmocka_unit_test(test_amxtui_ctrl_variant_viewer_set_data),
        cmocka_unit_test(test_amxtui_ctrl_variant_viewer_set_data_using_slot),
        cmocka_unit_test(test_amxtui_ctrl_variant_viewer_can_edit),
        cmocka_unit_test(test_amxtui_ctrl_variant_viewer_can_disable_edit),
        cmocka_unit_test(test_amxtui_ctrl_variant_viewer_edit_wrong_value),
        cmocka_unit_test(test_amxtui_ctrl_variant_viewer_can_select),
        cmocka_unit_test(test_amxtui_ctrl_variant_viewer_can_select_using_slot),
        cmocka_unit_test(test_amxtui_ctrl_variant_viewer_can_set_edit_color),
        cmocka_unit_test(test_amxtui_ctrl_check_node_has_children),
        cmocka_unit_test(test_amxtui_ctrl_check_node_hierarchy),
    };
    return cmocka_run_group_tests_name("amxtui-variant-viewer", tests, NULL, NULL);
}
