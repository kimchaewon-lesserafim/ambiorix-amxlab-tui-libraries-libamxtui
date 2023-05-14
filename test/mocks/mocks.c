#include <sys/ioctl.h>

#include "mocks.h"

struct winsize terminal_ws;

void read_sigalrm(void) {
    sigset_t mask;
    int sfd;
    struct signalfd_siginfo fdsi;
    ssize_t s;

    sigemptyset(&mask);
    sigaddset(&mask, SIGALRM);

    sigprocmask(SIG_BLOCK, &mask, NULL);

    sfd = signalfd(-1, &mask, 0);
    s = read(sfd, &fdsi, sizeof(struct signalfd_siginfo));
    assert_int_equal(s, sizeof(struct signalfd_siginfo));
    if(fdsi.ssi_signo == SIGALRM) {
        printf("Got SIGALRM\n");
    } else {
        printf("Read unexpected signal\n");
    }
}

void test_handle_signals(void) {
    while(amxp_signal_read() == 0) {
        printf(".");
    }
}

void set_terminal_size(int cols, int rows) {
    terminal_ws.ws_col = cols;
    terminal_ws.ws_row = rows;
}

WINDOW* __wrap_initscr(void) {
    return NULL;
}

int __wrap_start_color(void) {
    return 0;
}

int __wrap_cbreak(void) {
    return 0;
}

int __wrap_keypad(UNUSED WINDOW* w, UNUSED bool b) {
    return 0;
}

int __wrap_noecho(void) {
    return 0;
}

int __wrap_resize_term(UNUSED int r, UNUSED int c) {
    return 0;
}

int __wrap_mvwprintw(UNUSED WINDOW* w, UNUSED int r, UNUSED int c, UNUSED const char* txt, ...) {
    return 0;
}

int __wrap_ioctl(UNUSED int fd, unsigned long request, ...) {
    va_list args;

    va_start(args, request);
    if(request == TIOCGWINSZ) {
        struct winsize* ws = (struct winsize*) va_arg(args, struct winsize*);
        ws->ws_col = terminal_ws.ws_col;
        ws->ws_row = terminal_ws.ws_row;
    }
    va_end(args);

    return 0;
}

ssize_t __wrap_amxt_read(UNUSED int fd, char* buf, UNUSED size_t bufsize) {
    int rv = mock();
    unsigned char* bytes = mock_ptr_type(unsigned char*);

    for(int i = 0; i < rv; i++) {
        buf[i] = bytes[i];
    }
    return rv;
}

void test_key_down(void) {
    const unsigned char left[3] = {0x1b, 0x5b, 0x42};

    will_return(__wrap_amxt_read, 3);
    will_return(__wrap_amxt_read, left);
    assert_int_equal(amxtui_screen_read(), 0);
    test_handle_signals();
}

void test_key_up(void) {
    const unsigned char up[3] = {0x1b, 0x5b, 0x41};

    will_return(__wrap_amxt_read, 3);
    will_return(__wrap_amxt_read, up);
    assert_int_equal(amxtui_screen_read(), 0);
    test_handle_signals();
}

void test_key_left(void) {
    const unsigned char left[3] = {0x1b, 0x5b, 0x44};

    will_return(__wrap_amxt_read, 3);
    will_return(__wrap_amxt_read, left);
    assert_int_equal(amxtui_screen_read(), 0);
    test_handle_signals();
}

void test_key_right(void) {
    const unsigned char right[3] = {0x1b, 0x5b, 0x43};

    will_return(__wrap_amxt_read, 3);
    will_return(__wrap_amxt_read, right);
    assert_int_equal(amxtui_screen_read(), 0);
    test_handle_signals();
}

void test_key_home(void) {
    const unsigned char home[3] = {0x1b, 0x5b, 0x48};

    will_return(__wrap_amxt_read, 3);
    will_return(__wrap_amxt_read, home);
    assert_int_equal(amxtui_screen_read(), 0);
    test_handle_signals();
}

void test_key_end(void) {
    const unsigned char end[3] = {0x1b, 0x5b, 0x46};

    will_return(__wrap_amxt_read, 3);
    will_return(__wrap_amxt_read, end);
    assert_int_equal(amxtui_screen_read(), 0);
    test_handle_signals();
}

void test_key_toggle(void) {
    will_return(__wrap_amxt_read, 1);
    will_return(__wrap_amxt_read, " ");
    assert_int_equal(amxtui_screen_read(), 0);
    test_handle_signals();
}

void test_key_enter(void) {
    will_return(__wrap_amxt_read, 1);
    will_return(__wrap_amxt_read, "\n");
    assert_int_equal(amxtui_screen_read(), 0);
    test_handle_signals();
}

void test_key_backspace(void) {
    const unsigned char backspace[1] = {0x08};

    will_return(__wrap_amxt_read, 1);
    will_return(__wrap_amxt_read, backspace);
    assert_int_equal(amxtui_screen_read(), 0);
    test_handle_signals();
}

void test_key(const char* key) {
    will_return(__wrap_amxt_read, 1);
    will_return(__wrap_amxt_read, key);
    assert_int_equal(amxtui_screen_read(), 0);
    test_handle_signals();
}

void test_key_page_down(void) {
    const unsigned char page_down[4] = {0x1b, 0x5b, 0x36, 0x7e};

    will_return(__wrap_amxt_read, 4);
    will_return(__wrap_amxt_read, page_down);
    assert_int_equal(amxtui_screen_read(), 0);
    test_handle_signals();
}

void test_key_page_up(void) {
    const unsigned char page_up[4] = {0x1b, 0x5b, 0x35, 0x7e};

    will_return(__wrap_amxt_read, 4);
    will_return(__wrap_amxt_read, page_up);
    assert_int_equal(amxtui_screen_read(), 0);
    test_handle_signals();
}

void test_key_tab(void) {
    const unsigned char tab[1] = {0x09};

    will_return(__wrap_amxt_read, 1);
    will_return(__wrap_amxt_read, tab);
    assert_int_equal(amxtui_screen_read(), 0);
    test_handle_signals();
}
