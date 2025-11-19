#ifndef POW_H
#define POW_H

#include <stdint.h>
#include "block.h"

// SHA-512 PoW for main blockchain
int mine_block(Block* block, uint32_t difficulty);
int verify_pow(Block* block, uint32_t difficulty);
int count_leading_zeros(unsigned char* hash, int hash_size);

// e182 Mini-PoW (SHA-256) for transactions and marketplace
uint32_t mine_e182(const char* data, uint32_t target_zeros);
int verify_e182(const char* data, uint32_t nonce, uint32_t required_zeros);

#endif
