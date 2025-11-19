#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <stdint.h>
#include <time.h>

#define ADDRESS_SIZE 64

typedef struct Transaction {
    char sender[ADDRESS_SIZE];
    char recipient[ADDRESS_SIZE];
    uint64_t amount;  // Amount in "specks"
    time_t timestamp;
    unsigned char signature[64];
    uint32_t e182_proof;  // Mini-PoW proof (leading zeros count)
} Transaction;

// Function declarations
Transaction* create_transaction(const char* sender, const char* recipient, uint64_t amount);
int validate_transaction(Transaction* tx);
void print_transaction(Transaction* tx);
uint64_t specks_to_coins(uint64_t specks);
uint64_t coins_to_specks(double coins);

#endif
