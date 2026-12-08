#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

int main(void) {
    AvlSet *set = avlset_create();

    if (!set) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }
    char cmd[32];

    int status = EXIT_SUCCESS;
    while (scanf("%31s", cmd) == 1) {

        int32_t key;
        int32_t result;

        if (strcmp(cmd, "INSERT") == 0){
            if (scanf("%" SCNd32, &key) != 1){
                status = EXIT_FAILURE;
                break;
            }

            avlset_insert(set, key);
        }
        else if (strcmp(cmd, "DELETE") == 0){
            if (scanf("%" SCNd32, &key) != 1){
                status = EXIT_FAILURE;
                break;
            }

            avlset_delete(set, key);
        }
        else if (strcmp(cmd, "EXISTS") == 0){
            if (scanf("%" SCNd32, &key) != 1){
                status = EXIT_FAILURE;
                break;
            }

            if (avlset_exists(set, key)){
                printf("true\n");
            } else {
                printf("false\n");
            }
        }
        else if (strcmp(cmd, "NEXT") == 0){
            if (scanf("%" SCNd32, &key) != 1){
                status = EXIT_FAILURE;
                break;
            }

            if(avlset_next(set, key, &result)){
                printf("%" PRId32 "\n", result);
            } else {
                printf("none\n");
            }
        }
        else if (strcmp(cmd, "PREV") == 0){
            if (scanf("%" SCNd32, &key) != 1){
                status = EXIT_FAILURE;
                break;
            }

            if(avlset_prev(set, key, &result)){
                printf("%" PRId32 "\n", result);
            } else {
                printf("none\n");
            }
        }
    }
    avlset_destroy(set);
    return status;
}
