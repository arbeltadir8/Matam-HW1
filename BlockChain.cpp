#include "BlockChain.h"

#include <iostream>

#include "Transaction.h"

Block:: Block(const Transaction& transaction, string time):
transaction(transaction), time(time){}

Block:: Block(): time(""){}

Block::~Block() {
}

int BlockChainGetSize(const BlockChain& blockChain) {
  int counter = 0;
  Block *current_block = blockChain.head;
  while(current_block != nullptr) {
    counter++;
    current_block = current_block->next;
  }
  return counter;
}

int BlockChainPersonalBalance(const BlockChain& blockChain, const string& name) {
  const Block *currentBlock = blockChain.head;
  int count = 0;
  while(currentBlock != nullptr) {
    if(currentBlock->transaction.sender == name) {
      count += currentBlock->transaction.value;
    }

    if(currentBlock->transaction.receiver == name) {
      count -= currentBlock->transaction.value;
    }
    currentBlock = currentBlock->next;
  }
  return count;
}

void BlockChainAppendTransaction(
        BlockChain& blockChain,
        unsigned int value,
        const string& sender,
        const string& receiver,
        const string& timestamp
) {
  Transaction transaction;
  transaction.sender = sender;
  transaction.value = value;
  transaction.receiver = receiver;
  BlockChainAppendTransaction(blockChain, transaction, timestamp);
}

void BlockChainAppendTransaction(
        BlockChain& blockChain,
        const Transaction& transaction,
        const string& timestamp
) {
  Block *newBlock = new Block(transaction, timestamp);
  newBlock->next = nullptr;
  Block  *currentBlock = blockChain.head;
  if(blockChain.head == nullptr) {
    blockChain.head = newBlock;
  }else{
    while(currentBlock->next != nullptr) {
      currentBlock = currentBlock->next;
    }
    currentBlock->next = newBlock;
  }
}

BlockChain::~BlockChain() {
  Block* currentBlock = head;
  while(currentBlock != nullptr) {
    Block* delete_block = currentBlock;
    currentBlock = currentBlock->next;
    delete delete_block;
  }
}

BlockChain BlockChainLoad(ifstream& file) {
  unsigned int value;
  string sender, receiver, time;
  BlockChain blockchain;
  while(file >> sender >> receiver >> value >> time){
    BlockChainAppendTransaction(blockchain, value, sender, receiver, time);
  }
  return blockchain;
}

void BlockChainDump(const BlockChain& blockChain, ofstream& file) {
  Block *currentBlock = blockChain.head;
  file << "BlockChain Info:" << std::endl;
  for(int i = 1; currentBlock != nullptr ; i++) {
    file << i << "." << std::endl;
    TransactionDumpInfo(currentBlock->transaction, file);
    file << "Transaction timestamp: " << currentBlock->time << std::endl;
    currentBlock = currentBlock->next;
  }
}

void BlockChainDumpHashed(const BlockChain& blockChain, ofstream& file) {
  Block *currentBlock = blockChain.head;
  for(int i = 0 ; currentBlock != nullptr ; i++) {
    if(i > 0) {
      file << std::endl;
    }
    file << TransactionHashedMessage(currentBlock->transaction);
    currentBlock = currentBlock->next;
  }
}

bool BlockChainVerifyFile(const BlockChain& blockChain, std::ifstream& file) {
  Block *currentBlock = blockChain.head;
  currentBlock = blockChain.head;
  while(currentBlock != nullptr) {
    string tempHash;
    file >> tempHash;
    if(TransactionHashedMessage(currentBlock->transaction) == tempHash) {
      currentBlock = currentBlock->next;
      tempHash = "";
      continue;
    }
    return false;
  }
  string remindCheck;
  if(file >> remindCheck) {
    return false;
  }
  return true;
}




void BlockChainCompress(BlockChain& blockChain) {
  Block *currentBlock = blockChain.head;
  while(currentBlock != nullptr && currentBlock->next != nullptr) {
    if(currentBlock->transaction.sender == currentBlock->next->transaction.sender &&
      currentBlock->transaction.receiver == currentBlock->next->transaction.receiver) {
      currentBlock->transaction.value += currentBlock->next->transaction.value;
      Block *toDelete = currentBlock->next;
      currentBlock->next = currentBlock->next->next;
      delete toDelete;
      } else {
        currentBlock = currentBlock->next;
      }
  }
}

void BlockChainTransform(BlockChain& blockChain, updateFunction function) {
  Block *currentBlock = blockChain.head;
  while(currentBlock != nullptr) {
    currentBlock->transaction.value = function(currentBlock->transaction.value);
    currentBlock = currentBlock->next;
  }
}