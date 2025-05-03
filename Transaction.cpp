#pragma once

#include "Transaction.h"
#include <iostream>

using std::ofstream;
using namespace std;

void TransactionDumpInfo(const Transaction& transaction, ofstream& file){
  cout << "Sender Name:" << transaction.sender << endl;
  cout << "Reciver Name:" << transaction.receiver << endl;
  cout << "Transaction Value:" << transaction.value << endl;
  }