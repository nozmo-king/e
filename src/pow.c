#include "pow.h"
#include <openssl/sha.h>
#include <string.h>
#include <stdio.h>

// Count leading zero bits in a hash
int count_leading_zeros(unsigned char* hash, int hash_size) {
    int zeros = 0;
    for (int i = 0; i < hash_size; i++) {
        if (hash[i] == 0) {
            zeros += 8;
        } else {
            unsigned char byte = hash[i];
            while ((byte & 0x80) == 0) {
                zeros++;
                byte <<= 1;
            }
            break;
        }
    }
    return zeros;
}

// Mine a block using SHA-512 PoW
int mine_block(Block* block, uint32_t difficulty) {
    unsigned char hash[SHA512_DIGEST_LENGTH];
    block->nonce = 0;

    printf("Mining block %u with difficulty %u...\n", block->index, difficulty);

    while (1) {
        calculate_block_hash(block, hash);

        int leading_zeros = count_leading_zeros(hash, SHA512_DIGEST_LENGTH);

        if (leading_zeros >= difficulty) {
            memcpy(block->hash, hash, SHA512_DIGEST_LENGTH);
            printf("Block mined! Nonce: %llu, Leading zeros: %d\n",
                   (unsigned long long)block->nonce, leading_zeros);
            return 1;
        }

        block->nonce++;

        // Progress indicator every million attempts
        if (block->nonce % 1000000 == 0) {
            printf("Tried %llu nonces...\n", (unsigned long long)block->nonce);
        }
    }

    return 0;
}

// Verify PoW for a block
int verify_pow(Block* block, uint32_t difficulty) {
    unsigned char hash[SHA512_DIGEST_LENGTH];
    calculate_block_hash(block, hash);

    if (memcmp(hash, block->hash, SHA512_DIGEST_LENGTH) != 0) {
        return 0;  // Hash doesn't match
    }

    int leading_zeros = count_leading_zeros(hash, SHA512_DIGEST_LENGTH);
    return leading_zeros >= difficulty;
}

// e182 Mini-PoW using SHA-256
uint32_t mine_e182(const char* data, uint32_t target_zeros) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    uint32_t nonce = 0;
    char buffer[1024];

    while (1) {
        snprintf(buffer, sizeof(buffer), "%s%u", data, nonce);
        SHA256((unsigned char*)buffer, strlen(buffer), hash);

        int leading_zeros = count_leading_zeros(hash, SHA256_DIGEST_LENGTH);

        if (leading_zeros >= target_zeros) {
            return nonce;
        }

        nonce++;
    }

    return 0;
}

// Verify e182 Mini-PoW
int verify_e182(const char* data, uint32_t nonce, uint32_t required_zeros) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    char buffer[1024];

    snprintf(buffer, sizeof(buffer), "%s%u", data, nonce);
    SHA256((unsigned char*)buffer, strlen(buffer), hash);

    int leading_zeros = count_leading_zeros(hash, SHA256_DIGEST_LENGTH);
    return leading_zeros >= required_zeros;
}
