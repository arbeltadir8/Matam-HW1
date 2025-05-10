
#include "BlockChain.h"

BlockChain:: BlockChain(const Transaction& transaction, string time):
transaction(transaction), time(time){}


BlockChain::~BlockChain() {
  BlockChain *head = this -> next;
  while(head != nullptr) {
    BlockChain *toDelete = head;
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
  const BlockChain *current_block = &blockChain;
  while(current_block->next != nullptr) {
    counter++;
    current_block = current_block->next;
  }
  return counter;
}

int BlockChainPersonalBalance(const BlockChain& blockChain, const string& name) {
  BlockChain *currentBlock = BlockChain::head;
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
  Transaction tempTransaction(sender, receiver, value);
  blockChain.transaction = tempTransaction;
  blockChain.time = timestamp;
  blockChain.next = BlockChain::head;
  BlockChain::head = &blockChain;
}

void BlockChainAppendTransaction(
        BlockChain& blockChain,
        const Transaction& transaction,
        const string& timestamp
) {
  blockChain.transaction = transaction;
  blockChain.time = timestamp;
  blockChain.next = BlockChain::head;
  BlockChain::head = &blockChain;
}