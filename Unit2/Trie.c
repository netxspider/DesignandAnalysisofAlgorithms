#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define ALPHABET_SIZE 26

typedef struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    bool is_end_of_word;
} TrieNode;

static TrieNode *create_node(void) {
    return calloc(1, sizeof(TrieNode));
}

static bool is_valid_word(const char *word) {
    if (word == NULL) {
        return false;
    }

    for (size_t i = 0; word[i] != '\0'; i++) {
        if (word[i] < 'a' || word[i] > 'z') {
            return false;
        }
    }
    return true;
}

TrieNode *trie_create(void) {
    return create_node();
}

bool trie_insert(TrieNode *root, const char *word) {
    if (root == NULL || !is_valid_word(word)) {
        return false;
    }

    TrieNode *current = root;

    for (size_t i = 0; word[i] != '\0'; i++) {
        size_t index = (size_t)(word[i] - 'a');

        if (current->children[index] == NULL) {
            current->children[index] = create_node();
            if (current->children[index] == NULL) {
                return false;
            }
        }
        current = current->children[index];
    }

    current->is_end_of_word = true;
    return true;
}

bool trie_search(const TrieNode *root, const char *word) {
    if (root == NULL || !is_valid_word(word)) {
        return false;
    }

    const TrieNode *current = root;

    for (size_t i = 0; word[i] != '\0'; i++) {
        size_t index = (size_t)(word[i] - 'a');
        if (current->children[index] == NULL) {
            return false;
        }
        current = current->children[index];
    }

    return current->is_end_of_word;
}

void trie_free(TrieNode *root) {
    if (root == NULL) {
        return;
    }

    for (size_t i = 0; i < ALPHABET_SIZE; i++) {
        trie_free(root->children[i]);
    }
    free(root);
}

int main(void) {
    TrieNode *trie = trie_create();
    if (trie == NULL) {
        fprintf(stderr, "Failed to create the trie.\n");
        return EXIT_FAILURE;
    }

    const char *words[] = {"apple", "app", "bat"};
    for (size_t i = 0; i < sizeof(words) / sizeof(words[0]); i++) {
        if (!trie_insert(trie, words[i])) {
            fprintf(stderr, "Failed to insert \"%s\".\n", words[i]);
            trie_free(trie);
            return EXIT_FAILURE;
        }
    }

    printf("app: %s\n", trie_search(trie, "app") ? "found" : "not found");
    printf("ap:  %s\n", trie_search(trie, "ap") ? "found" : "not found");

    trie_free(trie);
    return EXIT_SUCCESS;
}