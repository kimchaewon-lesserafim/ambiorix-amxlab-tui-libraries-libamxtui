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

#ifndef __TEST_AMXTUI_MOCKS_H__
#define __TEST_AMXTUI_MOCKS_H__

#include <amxc/amxc_macros.h>
#include <ncurses.h>
#include <setjmp.h>
#include <cmocka.h>

#include <amxc/amxc.h>
#include <amxp/amxp.h>
#include <amxt/amxt_tty.h>

#include <amxtui/amxtui_screen.h>

void read_sigalrm(void);
void test_handle_signals(void);
void set_terminal_size(int cols, int rows);

WINDOW* __wrap_initscr(void);
int __wrap_start_color(void);
int __wrap_cbreak(void);
int __wrap_keypad(WINDOW* w, bool b);
int __wrap_noecho(void);
int __wrap_resize_term(int r, int c);
int __wrap_mvwprintw(WINDOW* w, int r, int c, const char* txt, ...);
ssize_t __wrap_amxt_read(int fd, char* buf, size_t bufsize);
int __wrap_ioctl(int fd, unsigned long request, ...);

void test_key_down(void);
void test_key_up(void);
void test_key_left(void);
void test_key_right(void);
void test_key_home(void);
void test_key_end(void);
void test_key_toggle(void);
void test_key_enter(void);
void test_key_backspace(void);
void test_key(const char* key);
void test_key_page_down(void);
void test_key_page_up(void);
void test_key_tab(void);

#endif // __TEST_AMXTUI_MOCKS_H__