# 'e' Blockchain Client - Usage Guide

## Building the Client

To compile the 'e' blockchain client:

```bash
make
```

To rebuild from scratch:

```bash
make rebuild
```

To clean build artifacts:

```bash
make clean
```

## Running the Client

After building, run the client with:

```bash
./e_blockchain
```

## Features

The client provides an interactive menu with the following options:

### 1. View Blockchain
Display all blocks in the blockchain, including:
- Block index and timestamp
- Nonce and difficulty
- Block rewards and size
- Transaction details
- Block hashes

### 2. Mine New Block
Mine a new block with any pending transactions using SHA-512 Proof-of-Work:
- Uses the difficulty level specified in the blockchain
- Automatically validates and adds the block to the chain
- Clears pending transactions upon successful mining

### 3. Add Transaction to Pending Pool
Create a new transaction:
- Enter sender address
- Enter recipient address
- Enter amount in coins (automatically converted to specks)
- Automatically mines an e182 mini-PoW proof for the transaction
- Adds transaction to pending pool (max 100 transactions)

### 4. Demo e182 Mini-PoW
Demonstrates the e182 mini-PoW system:
- Mines a SHA-256 based mini-PoW puzzle with 12 leading zeros
- Shows the nonce solution
- Verifies the proof

### 5. View Blockchain Statistics
Display comprehensive blockchain statistics:
- Total number of blocks
- Total transactions
- Current difficulty
- Current block size
- Current block reward
- Number of pending transactions

### 6. Exit
Exit the client

## Example Session

```bash
$ ./e_blockchain

███████╗
██╔════╝
███████╗
╚════██║
███████║
╚══════╝

Welcome to 'e' - The Next Generation Blockchain
Dual-layer PoW | SHA-512 + SHA-256 (e182)

Blockchain initialized with genesis block.

=== 'e' Blockchain Client ===
1. View blockchain
2. Mine new block
3. Add transaction to pending pool
4. Demo e182 mini-PoW
5. View blockchain statistics
6. Exit
Choose an option: 4

=== e182 Mini-PoW Demo ===
Mining e182 puzzle with 12 leading zeros...
e182 puzzle solved!
Data: marketplace_transaction_12345
Nonce: 523847
Verification: PASSED

Choose an option: 3

=== Create Transaction ===
Sender address: alice
Recipient address: bob
Amount (coins): 10.5
Mining e182 proof for transaction...
e182 proof mined: 298374
Transaction added to pending pool! Total pending: 1

Choose an option: 2

Mining new block...
Mining block 1 with difficulty 16...
Tried 1000000 nonces...
Tried 2000000 nonces...
Block mined! Nonce: 2847593, Leading zeros: 16
Block 1 successfully mined and added to blockchain!
```

## Key Concepts

### Dual-Layer Proof-of-Work
- **SHA-512**: Primary blockchain mining with configurable difficulty
- **SHA-256 (e182)**: Mini-PoW for transactions, marketplace access, and user engagement

### Specks and Coins
- 1 coin = 100,000,000 specks
- Specks enable microtransactions
- All internal calculations use specks for precision

### Block Rewards
- Initial reward: 50 coins (5,000,000,000 specks)
- Halving events reduce rewards and increase block size

### Block Size
- Initial size: 25 MB
- Doubles at each halving event for scalability

## Technical Details

### Difficulty
- Measured in leading zero bits in the hash
- Higher difficulty = more computational work required
- Default difficulty: 16 bits (adjustable for testing)

### e182 Requirements
- Transactions require 8 leading zeros minimum
- Marketplace actions can require varying difficulty levels
- Proof is verified before transaction acceptance

## Notes

- The client stores the blockchain in memory only (not persistent)
- SHA functions show deprecation warnings with OpenSSL 3.0+ (this is expected)
- Mining difficulty can be adjusted for testing purposes
- For production use, consider implementing persistent storage
