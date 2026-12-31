#include "huffman.h"
#include "memcheck.h"

// TODO: Task 1
bool calc_frequencies(Frequencies freqs, const char *path, const char **a_error)
{
    FILE *stream = fopen(path, "r");
    if (stream == NULL) {
        *a_error = strerror(errno);
        return false;
    }

    int ch;
    while ((ch = fgetc(stream)) != EOF) {
        freqs[(uchar)ch]++;
    }

    fclose(stream);
    return true;
}

//helper function comparing tree nodes
static int _cmp_tree_node(const void *a, const void *b)
{
    const TreeNode *node_a = (const TreeNode *)a;
    const TreeNode *node_b = (const TreeNode *)b;

    if (node_a->frequency != node_b->frequency) {
        
        return (node_a->frequency < node_b->frequency) ? -1 : 1;
    }

    return (int)node_a->character - (int)node_b->character;
}


// TODO: Task 1
TreeNode *make_huffman_tree(Frequencies freq)
{
    PQNode *pq = NULL;

    for (int c = 0; c < 256; c++) {
        if (freq[c] > 0) {
            TreeNode *leaf = my_malloc(sizeof(TreeNode));
            leaf->character = (uchar)c;
            leaf->frequency = freq[c];
            leaf->left = NULL;
            leaf->right = NULL;

            pq_enqueue(&pq, leaf, _cmp_tree_node);
        }
    }

    if (pq == NULL) {
        return NULL;
    }

    while (pq->next != NULL) {
        PQNode *node1 = pq_dequeue(&pq);
        PQNode *node2 = pq_dequeue(&pq);

        TreeNode *t1 = (TreeNode *)node1->a_value;
        TreeNode *t2 = (TreeNode *)node2->a_value;

        TreeNode *parent = my_malloc(sizeof(TreeNode));
        parent->character = '\0';  
        parent->frequency = t1->frequency + t2->frequency;
        parent->left = t1;
        parent->right = t2;
        my_free(node1);
        my_free(node2);

        pq_enqueue(&pq, parent, _cmp_tree_node);
    }
    PQNode *final_node = pq_dequeue(&pq);
    TreeNode *root = (TreeNode *)final_node->a_value;
    my_free(final_node);

    return root;
}

// TODO: Task 1
void destroy_huffman_tree(TreeNode **a_root)
{
    if (*a_root == NULL) {
        printf("tree zero");
        return;
    }

    destroy_huffman_tree(&((*a_root)->left));
    destroy_huffman_tree(&((*a_root)->right));

    my_free(*a_root);
    *a_root = NULL;
}

// TODO: Task 2
void write_coding_table(TreeNode *root, BitWriter *a_writer)
{
    if (root == NULL) {
        return;
    }
    write_coding_table(root->left, a_writer);
    write_coding_table(root->right, a_writer);

    bool is_leaf = (root->left == NULL && root->right == NULL);

    if (is_leaf) {
        write_bits(a_writer, 1, 1);             
        write_bits(a_writer, root->character, 8); 
    } else {
        write_bits(a_writer, 0, 1);               
    }
}

// helper function
static bool _find_encoding(TreeNode *node, uchar target, uint32_t code,
                            uint8_t depth, uint32_t *out_code, uint8_t *out_depth)
{
    if (node == NULL) {
        return false;
    }

    bool is_leaf = (node->left == NULL && node->right == NULL);
    if (is_leaf) {
        if (node->character == target) {
            *out_code = code;
            *out_depth = depth;
            return true;
        }
        return false;
    }
    if (_find_encoding(node->left, target, code << 1, depth + 1, out_code, out_depth)) {
        return true;
    }
    if (_find_encoding(node->right, target, (code << 1) | 1, depth + 1, out_code, out_depth)) {
        return true;
    }

    return false;
}
// TODO: Task 2
void write_compressed(BitWriter *a_writer, uint8_t *uncompressed_bytes, TreeNode *root)
{
    if (root == NULL || uncompressed_bytes == NULL) {
        return;
    }
    size_t total_chars = root->frequency;

    bool root_is_leaf = (root->left == NULL && root->right == NULL);

    for (size_t i = 0; i < total_chars; i++) {
        uchar ch = uncompressed_bytes[i];

        if (root_is_leaf) {
            write_bits(a_writer, 0, 1);
            continue;
        }

        uint32_t code = 0;
        uint8_t depth = 0;
        _find_encoding(root, ch, 0, 0, &code, &depth);

        for (int b = depth - 1; b >= 0; b--) {
            uint8_t bit = (code >> b) & 1;
            write_bits(a_writer, bit, 1);
        }
    }
}
