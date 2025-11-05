#include "types.h"
#include "user.h"

int
main(int argc, char* argv[])
{
    trace();
    if (argc < 2) {
        printf(1, "usage: strace command [args]\n");
        exit();
    }

    exec(argv[1], argv + 1);
    printf(1, "exec %s failed\n", argv[1]);
    exit();
}

