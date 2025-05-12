#include "Transaction.h"
#include "Utilities.h"
#include <iostream>

using std::ofstream;
using namespace std;

Transaction::Transaction(): value(0), sender(""), receiver("") {}

Transaction::Transaction(string sender, string receiver, unsigned int value)
: value(value), sender(sender), receiver(receiver) {}

Transaction::~Transaction(){}

void TransactionDumpInfo(const Transaction& transaction, ofstream& file){
  file << "Sender Name: " << transaction.sender << endl;
  file << "Receiver Name: " << transaction.receiver << endl;
  file << "Transaction Value: " << transaction.value << endl;
  }

string TransactionHashedMessage(const Transaction& transaction){
  return UtilitiesFunctions::hash(transaction.value, transaction.sender, transaction.receiver);
  }

bool TransactionVerifyHashedMessage(
        const Transaction& transaction,
        string hashedMessage
) {
    return (TransactionHashedMessage(transaction) == hashedMessage);
}