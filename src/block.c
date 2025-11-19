#include "block.h"
#include "transaction.h"
#include "utils.h"
#include <openssl/sha.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define INITIAL_BLOCK_SIZE_MB 25
#define INITIAL_REWARD 5000000000ULL  // 50 coins in specks
#define INITIAL_DIFFICULTY 16  // 16 leading zero bits

// Calculate hash for a block using SHA-512
void calculate_block_hash(Block* block, unsigned char* hash_output) {
    SHA512_CTX ctx;
    SHA512_Init(&ctx);

    // Hash block metadata
    SHA512_Update(&ctx, &block->index, sizeof(block->index));
    SHA512_Update(&ctx, &block->timestamp, sizeof(block->timestamp));
    SHA512_Update(&ctx, &block->nonce, sizeof(block->nonce));
    SHA512_Update(&ctx, block->prev_hash, HASH_SIZE);
    SHA512_Update(&ctx, &block->difficulty, sizeof(block->difficulty));

    // Hash transactions
    for (uint32_t i = 0; i < block->transaction_count; i++) {
        Transaction* tx = &block->transactions[i];
        SHA512_Update(&ctx, tx->sender, strlen(tx->sender));
        SHA512_Update(&ctx, tx->recipient, strlen(tx->recipient));
        SHA512_Update(&ctx, &tx->amount, sizeof(tx->amount));
        SHA512_Update(&ctx, &tx->timestamp, sizeof(tx->timestamp));
    }

    SHA512_Final(hash_output, &ctx);
}

// Create genesis block
Block* create_genesis_block() {
    Block* genesis = (Block*)malloc(sizeof(Block));
    if (!genesis) return NULL;

    genesis->index = 0;
    genesis->timestamp = time(NULL);
    genesis->nonce = 0;
    memset(genesis->prev_hash, 0, HASH_SIZE);
    genesis->difficulty = INITIAL_DIFFICULTY;
    genesis->block_reward = INITIAL_REWARD;
    genesis->block_size_mb = INITIAL_BLOCK_SIZE_MB;

    // No transactions in genesis block
    genesis->transactions = NULL;
    genesis->transaction_count = 0;

    // Calculate hash
    calculate_block_hash(genesis, genesis->hash);

    return genesis;
}

// Create a new block
Block* create_new_block(Block* prev_block, Transaction* transactions, uint32_t tx_count) {
    if (!prev_block) return NULL;

    Block* block = (Block*)malloc(sizeof(Block));
    if (!block) return NULL;

    block->index = prev_block->index + 1;
    block->timestamp = time(NULL);
    block->nonce = 0;
    memcpy(block->prev_hash, prev_block->hash, HASH_SIZE);

    // Copy previous block's difficulty and reward
    // (In a real implementation, this would adjust based on halving schedule)
    block->difficulty = prev_block->difficulty;
    block->block_reward = prev_block->block_reward;
    block->block_size_mb = prev_block->block_size_mb;

    // Copy transactions
    if (tx_count > 0 && transactions) {
        block->transactions = (Transaction*)malloc(sizeof(Transaction) * tx_count);
        if (!block->transactions) {
            free(block);
            return NULL;
        }
        memcpy(block->transactions, transactions, sizeof(Transaction) * tx_count);
        block->transaction_count = tx_count;
    } else {
        block->transactions = NULL;
        block->transaction_count = 0;
    }

    memset(block->hash, 0, HASH_SIZE);

    return block;
}

// Validate a block
int validate_block(Block* block, Block* prev_block) {
    if (!block || !prev_block) return 0;

    // Check index
    if (block->index != prev_block->index + 1) {
        return 0;
    }

    // Check previous hash
    if (memcmp(block->prev_hash, prev_block->hash, HASH_SIZE) != 0) {
        return 0;
    }

    // Verify hash
    unsigned char calculated_hash[HASH_SIZE];
    calculate_block_hash(block, calculated_hash);
    if (memcmp(calculated_hash, block->hash, HASH_SIZE) != 0) {
        return 0;
    }

    // Validate all transactions
    for (uint32_t i = 0; i < block->transaction_count; i++) {
        if (!validate_transaction(&block->transactions[i])) {
            return 0;
        }
    }

    return 1;
}

// Convert hash to hex string
char* hash_to_string(unsigned char* hash) {
    static char hex_string[HASH_SIZE * 2 + 1];
    for (int i = 0; i < HASH_SIZE; i++) {
        sprintf(&hex_string[i * 2], "%02x", hash[i]);
    }
    hex_string[HASH_SIZE * 2] = '\0';
    return hex_string;
}

// Print block information
void print_block(Block* block) {
    if (!block) return;

    printf("\n=== Block %u ===\n", block->index);
    printf("Timestamp: %ld\n", (long)block->timestamp);
    printf("Nonce: %llu\n", (unsigned long long)block->nonce);
    printf("Difficulty: %u\n", block->difficulty);
    printf("Block Reward: %llu specks\n", (unsigned long long)block->block_reward);
    printf("Block Size: %u MB\n", block->block_size_mb);
    printf("Transactions: %u\n", block->transaction_count);
    printf("Previous Hash: %s\n", hash_to_string(block->prev_hash));
    printf("Block Hash: %s\n", hash_to_string(block->hash));

    // Print transactions
    for (uint32_t i = 0; i < block->transaction_count; i++) {
        print_transaction(&block->transactions[i]);
    }

    printf("================\n\n");
}

// Free block memory
void free_block(Block* block) {
    if (!block) return;

    if (block->transactions) {
        free(block->transactions);
    }
    free(block);
}
