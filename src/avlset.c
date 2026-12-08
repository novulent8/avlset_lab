#include "avlset.h"
#include <stdlib.h>


typedef struct AvlNode {
    int32_t key;
    struct AvlNode *left;
    struct AvlNode *right;
    int height;
} AvlNode;

struct AvlSet {
    AvlNode *root;
};

static int node_height(const AvlNode *node){
    if (node == NULL){
        return 0;
    }
    
    return node->height;
}

static int node_balance(const AvlNode *node){
    if (node == NULL){
        return 0;
    }

    return node_height(node->left) - node_height(node->right);
}

static void update_height(AvlNode *node){
    if (node == NULL){
        return;
    }

    int left_height = node_height(node->left);
    int right_height = node_height(node->right);

    node->height = 1 + (left_height > right_height ? left_height : right_height);
}

static AvlNode *rotate_right(AvlNode *y){
    AvlNode *x = y->left;
    AvlNode *z = x->right;
    y->left = z;
    x->right = y;


//сначала нижний узел обновляем потом верхний!!!!! 
    update_height(y);
    update_height(x);

    return x;
}

static AvlNode *rotate_left(AvlNode *y){
    AvlNode *x = y->right;
    AvlNode *z = x->left;
    y->right = z;
    x->left = y;

    update_height(y);
    update_height(x);

    return x;
}

static AvlNode *balance_after_change(AvlNode *node){
    if (node == NULL){
        return NULL;
    }

    update_height(node);
    int balance = node_balance(node);

//LL
    if (balance > 1 && node_balance(node->left) >= 0){
        return rotate_right(node);
    }

//LR
    if (balance > 1 && node_balance(node->left) < 0){
        node->left = rotate_left(node->left);
        return rotate_right(node);
    }

//RR
    if (balance < -1 && node_balance(node->right) <= 0){
        return rotate_left(node);
    }

//RL
    if (balance < -1 && node_balance(node->right) > 0){
        node->right = rotate_right(node->right);
        return rotate_left(node);
    }

    return node;
}

//для avlset_clear
static void free_tree(AvlNode *node){
    if (node == NULL){
        return;
    }

    free_tree(node->left);
    free_tree(node->right);
    free(node);
}

//для avlset_insert
static AvlNode *insert(AvlNode *node, int32_t key){
    if (node == NULL){
        AvlNode *new_node = malloc(sizeof(AvlNode));
        if (new_node == NULL){
            return NULL;
        }
        new_node->key = key;
        new_node->left = NULL;
        new_node->right = NULL;
        new_node->height = 1; 

        return new_node;
    }

    if (key < node->key){
        node->left = insert(node->left, key);
    }

    else if (key > node->key){
        node->right = insert(node->right, key);
    } else {
        return node;
    }

    return balance_after_change(node);

}
//для avlset_delete 2 следующие функции
static AvlNode *find_min(AvlNode *node){
    while (node->left != NULL){
        node = node->left;
    }
    return node;
}

static AvlNode *delete_node(AvlNode *node, int32_t key){
    if (node == NULL){
        return NULL;
    }

    if (key < node->key){
        node->left = delete_node(node->left, key);
    }

    else if (key > node->key){
        node->right = delete_node(node->right, key);
    }
    else{

        if (node->left == NULL && node->right == NULL){
            free(node);
            return NULL;
        }

        if (node->left == NULL && node->right != NULL){
            AvlNode *new_node = node->right;
            free(node);
            return new_node;
        }

        if (node->left != NULL && node->right == NULL){
            AvlNode *new_node = node->left;
            free(node);
            return new_node;
        }

        node->key = find_min(node->right)->key;
        node->right = delete_node(node->right, node->key);
    }

    return balance_after_change(node);

}

//для avlset_exists
static bool exists_node(AvlNode *node, int32_t key){

    if (node == NULL){
        return false;
    }

    if (key == node->key){
        return true;
    }

    else if (key < node->key){
        return exists_node(node->left, key);
    }

    else {
        return exists_node(node->right, key);
    }

}

//для avlset_next
static AvlNode *node_next(AvlNode *node, int32_t key){
    AvlNode *result = NULL;

    while (node != NULL){
        if (node->key > key){
            result = node;
            node = node->left;
        }
        else{
            node = node->right;
        }
    }
    return result;
}

//для avlset_prev
static AvlNode *node_prev(AvlNode *node, int32_t key){
    AvlNode *result = NULL;
    
    while (node != NULL){
        if (node->key < key){
            result = node;
            node = node->right;
        }
        else{
            node = node->left;
        }
    }
    return result;
}








AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

void avlset_clear(AvlSet *set) {
    if (!set){
        return;
    }

    free_tree(set->root);

    set->root = NULL;

}

void avlset_destroy(AvlSet *set) {
    if (!set)
        return;
    avlset_clear(set);
    free(set);
}

void avlset_insert(AvlSet *set, int32_t key) {
    if (!set)
        return;
    set->root = insert(set->root, key);
}

void avlset_delete(AvlSet *set, int32_t key) {
    if (!set)
        return;
    set->root = delete_node(set->root, key);
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    if (!set)
        return false;
    return exists_node(set->root, key);
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    if (!set)
        return false;
    
    AvlNode *next = node_next(set->root, key);

    if (next == NULL){
        return false;
    }

    *result = next->key;
    
    return true;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    if (!set)
        return false;
    AvlNode *prev = node_prev(set->root, key);

    if (prev == NULL){
        return false;
    }

    *result = prev->key;

    return true;
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    (void)set;
    (void)k;
    (void)result;
    return false; /* TODO */
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    (void)set;
    (void)key;
    return 0; /* TODO */
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0; /* TODO */
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0; /* TODO */
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right; /* TODO */
}
