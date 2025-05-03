#pragma once

#include "Transaction.h"
#include "Utilities.h"
#include <iostream>

using std::ofstream;
using namespace std;

void TransactionDumpInfo(const Transaction& transaction, ofstream& file){
  file << "Sender Name:" << transaction.sender << endl;
  file << "Receiver Name:" << transaction.receiver << endl;
  file << "Transaction Value:" << transaction.value << endl;
  }

string TransactionHashedMessage(const Transaction& transaction){
  return Utilities::hash(transaction.value, transaction.sender, transaction.receiver);
  }