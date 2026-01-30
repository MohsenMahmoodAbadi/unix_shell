#include "shell.h"

void setup_signal_handlers(void) {
    signal(SIGCHLD, SIG_IGN);  // نادیده گرفتن SIGCHLD
    signal(SIGINT, SIG_IGN);   // نادیده گرفتن Ctrl+C در والد
}