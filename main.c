#include "avlset.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    AvlSet *set = avlset_create();
    if (!set)
        return EXIT_FAILURE;

    char cmd[32];
    int32_t x, result;

    while (scanf("%31s", cmd) == 1) {
        if (strcmp(cmd, "INSERT") == 0) {
            if (scanf("%" SCNd32, &x) != 1)
                break;
            avlset_insert(set, x);
        } else if (strcmp(cmd, "DELETE") == 0) {
            if (scanf("%" SCNd32, &x) != 1)
                break;
            avlset_delete(set, x);
        } else if (strcmp(cmd, "EXISTS") == 0) {
            if (scanf("%" SCNd32, &x) != 1)
                break;
            puts(avlset_exists(set, x) ? "true" : "false");
        } else if (strcmp(cmd, "NEXT") == 0) {
            if (scanf("%" SCNd32, &x) != 1)
                break;
            if (avlset_next(set, x, &result))
                printf("%" PRId32 "\n", result);
            else
                puts("none");
        } else if (strcmp(cmd, "PREV") == 0) {
            if (scanf("%" SCNd32, &x) != 1)
                break;
            if (avlset_prev(set, x, &result))
                printf("%" PRId32 "\n", result);
            else
                puts("none");
        }
    }

    avlset_destroy(set);
    return EXIT_SUCCESS;
}
