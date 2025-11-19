#include "transaction.h"
#include "pow.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define SPECKS_PER_COIN 100000000ULL  // 100 million specks per coin

// Create a new transaction
Transaction* create_transaction(const char* sender, const char* recipient, uint64_t amount) {
    Transaction* tx = (Transaction*)malloc(sizeof(Transaction));
    if (!tx) return NULL;

    strncpy(tx->sender, sender, ADDRESS_SIZE - 1);
    tx->sender[ADDRESS_SIZE - 1] = '\0';

    strncpy(tx->recipient, recipient, ADDRESS_SIZE - 1);
    tx->recipient[ADDRESS_SIZE - 1] = '\0';

    tx->amount = amount;
    tx->timestamp = time(NULL);
    memset(tx->signature, 0, 64);
    tx->e182_proof = 0;

    return tx;
}

// Validate transaction
int validate_transaction(Transaction* tx) {
    if (!tx) return 0;
    if (tx->amount == 0) return 0;
    if (strlen(tx->sender) == 0 || strlen(tx->recipient) == 0) return 0;

    // Verify e182 mini-PoW if proof exists
    if (tx->e182_proof > 0) {
        char data[256];
        snprintf(data, sizeof(data), "%s:%s:%llu:%ld",
                 tx->sender, tx->recipient,
                 (unsigned long long)tx->amount,
                 (long)tx->timestamp);

        // Require at least 8 leading zeros for e182
        if (!verify_e182(data, tx->e182_proof, 8)) {
            return 0;
        }
    }

    return 1;
}

// Print transaction details
void print_transaction(Transaction* tx) {
    if (!tx) return;

    printf("  Transaction:\n");
    printf("    From: %s\n", tx->sender);
    printf("    To: %s\n", tx->recipient);
    printf("    Amount: %llu specks (%.8f coins)\n",
           (unsigned long long)tx->amount,
           (double)tx->amount / SPECKS_PER_COIN);
    printf("    Timestamp: %ld\n", (long)tx->timestamp);
    printf("    e182 Proof: %u\n", tx->e182_proof);
}

// Convert specks to coins
uint64_t specks_to_coins(uint64_t specks) {
    return specks / SPECKS_PER_COIN;
}

// Convert coins to specks
uint64_t coins_to_specks(double coins) {
    return (uint64_t)(coins * SPECKS_PER_COIN);
}
