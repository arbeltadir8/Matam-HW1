#include "Transaction.h"
#include "Utilities.h"
#include <iostream>

#include "BlockChain.h"

using namespace std;

int main() {

    BlockChain main()
    Transaction myTransaction("arbel", "avi", 1000);
    cout << TransactionVerifyHashedMessage(myTransaction, TransactionHashedMessage(myTransaction)) << endl;
    return 0;
}