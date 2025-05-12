#pragma once
#include "BlockChain.h"
#include "Transaction.h"

Block:: Block(const Transaction& transaction, string time):
transaction(transaction), time(time){}

Block:: Block(): time(""){}


Block::~Block() {
  Block *head = this -> next;
  while(head != nullptr) {
    Block *toDelete = head;
    head = head -> next;
    delete toDelete;
  }
}

void BlockChain::addBlock(const Transaction& transaction, string time) {
  BlockChain *ptr = new BlockChain(transaction, time);
  ptr -> next = head;
  head = ptr;
}

int BlockChainGetSize(const BlockChain& blockChain) {
  int counter = 0;
  Block *current_block = blockChain.head;
  while(current_block->next != nullptr) {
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
  Transaction transaction(sender, receiver, value);
  Block newBlock(transaction, timestamp);
  newBlock.next = blockChain.head;
  blockChain.head = &newBlock;
}

void BlockChainAppendTransaction(
        BlockChain& blockChain,
        const Transaction& transaction,
        const string& timestamp
) {
  Block newBlock(transaction, timestamp);
  newBlock.next = blockChain.head;
  blockChain.head = &newBlock;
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
  TransactionDumpInfo(blockChain.head->transaction, file);
  file << blockChain.head->time;
}

void BlockChainDumpHashed(const BlockChain& blockChain, ofstream& file) {
  Block *currentBlock = blockChain.head;
  while(currentBlock != nullptr) {
    file << std::endl;
    file << TransactionHashedMessage(currentBlock->transaction);
  }
}

bool BlockChainVerifyFile(const BlockChain& blockChain, std::ifstream& file) {
  Block *currentBlock = blockChain.head;
  while(currentBlock != nullptr) {
    string tempHash;
    file >> tempHash;
    if(TransactionHashedMessage(currentBlock->transaction) == tempHash) {
      currentBlock = currentBlock->next;
      continue;
    }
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
      currentBlock->next = currentBlock->next->next;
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