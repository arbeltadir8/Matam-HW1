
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

