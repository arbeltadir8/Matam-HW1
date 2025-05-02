
#include "BlockChain.h"

BlockChain:: BlockChain(string sender, string reciver, const unsigned int
  value) : sender(sender), reciver(reciver),value(value), next(nullptr) {}


BlockChain::~BlockChain() {
  BlockChain *head = this -> next;
  while(head != nullptr) {
    BlockChain *toDelete = head;
    head = head -> next;
    delete toDelete;
  }
}
void BlockChain::addblock(string sender, string reciver, const unsigned int
  value) {
  BlockChain *ptr = new BlockChain();
  ptr -> sender = sender;
  ptr -> reciver = reciver;
  ptr -> value = value;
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