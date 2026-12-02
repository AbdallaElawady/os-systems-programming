#include "types.h"
#include "user.h"

int
main(int argc, char *argv[])
{

    int test = count();
    if (test == 0) {
        trace("test.txt");
    }
    printf(1, "hello my name is %s %d\n", argv[0], test);
    exit();
}
