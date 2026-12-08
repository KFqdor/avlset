#include "avlset.h"
#include <stdlib.h>

struct Node {
    int32_t key;
    struct Node *left;
    struct Node *right;
};

struct AvlSet {
    struct Node *root;
};

static struct Node *find_node(const struct Node *node, int32_t key) {
    while (node && node->key != key) {
        if (key < node->key)
            node = node->left;
        else
            node = node->right;
    }
    return (struct Node *)node;
}

static void clear_node(struct Node *node) {
    if (!node)
        return;
    clear_node(node->left);
    clear_node(node->right);
    free(node);
}

static struct Node *delete_node(struct Node *node, int32_t key) {
    if (!node)
        return NULL;

    if (key < node->key) {
        node->left = delete_node(node->left, key);
    } else if (key > node->key) {
        node->right = delete_node(node->right, key);
    } else {
        if (!node->left) {
            struct Node *right = node->right;
            free(node);
            return right;
        }
        if (!node->right) {
            struct Node *left = node->left;
            free(node);
            return left;
        }

        struct Node *min = node->right;
        while (min->left)
            min = min->left;
        node->key = min->key;
        node->right = delete_node(node->right, min->key);
    }
    return node;
}

AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

void avlset_clear(AvlSet *set) {
    if (!set)
        return;
    clear_node(set->root);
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

    struct Node **cur = &set->root;
    while (*cur) {
        if (key == (*cur)->key)
            return;
        if (key < (*cur)->key)
            cur = &(*cur)->left;
        else
            cur = &(*cur)->right;
    }

    *cur = malloc(sizeof(struct Node));
    if (!*cur)
        return;
    (*cur)->key = key;
    (*cur)->left = NULL;
    (*cur)->right = NULL;
}

void avlset_delete(AvlSet *set, int32_t key) {
    if (set)
        set->root = delete_node(set->root, key);
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    return set && find_node(set->root, key) != NULL;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    if (!set || !result)
        return false;

    const struct Node *node = set->root;
    const struct Node *best = NULL;
    while (node) {
        if (node->key > key) {
            best = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    if (!best)
        return false;
    *result = best->key;
    return true;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    if (!set || !result)
        return false;

    const struct Node *node = set->root;
    const struct Node *best = NULL;
    while (node) {
        if (node->key < key) {
            best = node;
            node = node->right;
        } else {
            node = node->left;
        }
    }
    if (!best)
        return false;
    *result = best->key;
    return true;
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    (void)set;
    (void)k;
    (void)result;
    return false;
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    (void)set;
    (void)key;
    return 0;
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0;
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0;
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
}
