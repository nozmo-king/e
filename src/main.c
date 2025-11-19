#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "block.h"
#include "transaction.h"
#include "pow.h"
#include "utils.h"

#define MAX_BLOCKCHAIN_SIZE 1000

typedef struct Blockchain {
    Block** blocks;
    uint32_t length;
    uint32_t capacity;
} Blockchain;

// Initialize blockchain
Blockchain* init_blockchain() {
    Blockchain* chain = (Blockchain*)malloc(sizeof(Blockchain));
    if (!chain) return NULL;

    chain->capacity = MAX_BLOCKCHAIN_SIZE;
    chain->blocks = (Block**)malloc(sizeof(Block*) * chain->capacity);
    if (!chain->blocks) {
        free(chain);
        return NULL;
    }

    chain->length = 0;

    // Create genesis block
    Block* genesis = create_genesis_block();
    if (!genesis) {
        free(chain->blocks);
        free(chain);
        return NULL;
    }

    chain->blocks[0] = genesis;
    chain->length = 1;

    printf("Blockchain initialized with genesis block.\n");
    return chain;
}

// Add block to blockchain
int add_block(Blockchain* chain, Block* block) {
    if (!chain || !block) return 0;
    if (chain->length >= chain->capacity) return 0;

    // Validate block
    if (chain->length > 0) {
        Block* prev_block = chain->blocks[chain->length - 1];
        if (!validate_block(block, prev_block)) {
            printf("Block validation failed!\n");
            return 0;
        }
    }

    chain->blocks[chain->length] = block;
    chain->length++;

    return 1;
}

// Get latest block
Block* get_latest_block(Blockchain* chain) {
    if (!chain || chain->length == 0) return NULL;
    return chain->blocks[chain->length - 1];
}

// Print blockchain
void print_blockchain(Blockchain* chain) {
    if (!chain) return;

    printf("\n========== BLOCKCHAIN ==========\n");
    printf("Total blocks: %u\n", chain->length);

    for (uint32_t i = 0; i < chain->length; i++) {
        print_block(chain->blocks[i]);
    }

    printf("================================\n\n");
}

// Free blockchain
void free_blockchain(Blockchain* chain) {
    if (!chain) return;

    for (uint32_t i = 0; i < chain->length; i++) {
        free_block(chain->blocks[i]);
    }

    free(chain->blocks);
    free(chain);
}

// Demo: Mine e182 mini-PoW
void demo_e182() {
    printf("\n=== e182 Mini-PoW Demo ===\n");
    printf("Mining e182 puzzle with 12 leading zeros...\n");

    const char* data = "marketplace_transaction_12345";
    uint32_t nonce = mine_e182(data, 12);

    printf("e182 puzzle solved!\n");
    printf("Data: %s\n", data);
    printf("Nonce: %u\n", nonce);
    printf("Verification: %s\n\n",
           verify_e182(data, nonce, 12) ? "PASSED" : "FAILED");
}

// Show menu
void show_menu() {
    printf("\n=== 'e' Blockchain Client ===\n");
    printf("1. View blockchain\n");
    printf("2. Mine new block\n");
    printf("3. Add transaction to pending pool\n");
    printf("4. Demo e182 mini-PoW\n");
    printf("5. View blockchain statistics\n");
    printf("6. Exit\n");
    printf("Choose an option: ");
}

// Main function
int main() {
    printf("\n");
    printf("███████╗\n");
    printf("██╔════╝\n");
    printf("███████╗\n");
    printf("╚════██║\n");
    printf("███████║\n");
    printf("╚══════╝\n\n");

    printf("Welcome to 'e' - The Next Generation Blockchain\n");
    printf("Dual-layer PoW | SHA-512 + SHA-256 (e182)\n\n");

    Blockchain* chain = init_blockchain();
    if (!chain) {
        printf("Failed to initialize blockchain!\n");
        return 1;
    }

    // Pending transactions pool
    Transaction pending_tx[100];
    int pending_count = 0;

    int running = 1;
    while (running) {
        show_menu();

        int choice;
        if (scanf("%d", &choice) != 1) {
            // Clear input buffer
            while (getchar() != '\n');
            printf("Invalid input!\n");
            continue;
        }

        switch (choice) {
            case 1:
                print_blockchain(chain);
                break;

            case 2: {
                printf("\nMining new block...\n");
                Block* latest = get_latest_block(chain);

                // Create new block with pending transactions
                Block* new_block = create_new_block(latest, pending_tx, pending_count);
                if (!new_block) {
                    printf("Failed to create block!\n");
                    break;
                }

                // Mine the block
                if (mine_block(new_block, new_block->difficulty)) {
                    if (add_block(chain, new_block)) {
                        printf("Block %u successfully mined and added to blockchain!\n", new_block->index);
                        pending_count = 0;  // Clear pending transactions
                    } else {
                        printf("Failed to add block to chain!\n");
                        free_block(new_block);
                    }
                } else {
                    printf("Mining failed!\n");
                    free_block(new_block);
                }
                break;
            }

            case 3: {
                if (pending_count >= 100) {
                    printf("Pending transaction pool is full! Mine a block first.\n");
                    break;
                }

                printf("\n=== Create Transaction ===\n");
                char sender[ADDRESS_SIZE], recipient[ADDRESS_SIZE];
                double amount_coins;

                printf("Sender address: ");
                scanf("%63s", sender);
                printf("Recipient address: ");
                scanf("%63s", recipient);
                printf("Amount (coins): ");
                scanf("%lf", &amount_coins);

                uint64_t amount_specks = coins_to_specks(amount_coins);

                Transaction* tx = create_transaction(sender, recipient, amount_specks);
                if (tx) {
                    // Mine e182 proof for transaction
                    printf("Mining e182 proof for transaction...\n");
                    char tx_data[256];
                    snprintf(tx_data, sizeof(tx_data), "%s:%s:%llu:%ld",
                             tx->sender, tx->recipient,
                             (unsigned long long)tx->amount,
                             (long)tx->timestamp);
                    tx->e182_proof = mine_e182(tx_data, 8);
                    printf("e182 proof mined: %u\n", tx->e182_proof);

                    pending_tx[pending_count] = *tx;
                    pending_count++;
                    free(tx);

                    printf("Transaction added to pending pool! Total pending: %d\n", pending_count);
                } else {
                    printf("Failed to create transaction!\n");
                }
                break;
            }

            case 4:
                demo_e182();
                break;

            case 5: {
                printf("\n=== Blockchain Statistics ===\n");
                printf("Total blocks: %u\n", chain->length);
                printf("Total transactions: ");
                uint32_t total_tx = 0;
                for (uint32_t i = 0; i < chain->length; i++) {
                    total_tx += chain->blocks[i]->transaction_count;
                }
                printf("%u\n", total_tx);

                Block* latest = get_latest_block(chain);
                printf("Current difficulty: %u\n", latest->difficulty);
                printf("Current block size: %u MB\n", latest->block_size_mb);
                printf("Current block reward: %llu specks (%.2f coins)\n",
                       (unsigned long long)latest->block_reward,
                       (double)latest->block_reward / 100000000.0);
                printf("Pending transactions: %d\n", pending_count);
                printf("============================\n");
                break;
            }

            case 6:
                printf("\nThank you for using 'e' blockchain!\n");
                running = 0;
                break;

            default:
                printf("Invalid option!\n");
                break;
        }
    }

    free_blockchain(chain);
    return 0;
}
