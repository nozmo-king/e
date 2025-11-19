#ifndef BLOCK_H
#define BLOCK_H

#include <stdint.h>
#include <time.h>

#define HASH_SIZE 64  // SHA-512 produces 64 bytes
#define MAX_TRANSACTIONS 1000

typedef struct Transaction Transaction;

typedef struct Block {
    uint32_t index;
    time_t timestamp;
    uint64_t nonce;
    unsigned char prev_hash[HASH_SIZE];
    unsigned char hash[HASH_SIZE];
    Transaction* transactions;
    uint32_t transaction_count;
    uint32_t difficulty;
    uint64_t block_reward;
    uint32_t block_size_mb;
} Block;

// Function declarations
Block* create_genesis_block();
Block* create_new_block(Block* prev_block, Transaction* transactions, uint32_t tx_count);
void calculate_block_hash(Block* block, unsigned char* hash_output);
int validate_block(Block* block, Block* prev_block);
void print_block(Block* block);
void free_block(Block* block);
char* hash_to_string(unsigned char* hash);

#endif
