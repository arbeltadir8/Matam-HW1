#include "Transaction.h"
#include "Utilities.h"
#include <iostream>

using namespace std;

int main() {

    Transaction myTransaction("arbel", "avi", 1000);
    cout << TransactionVerifyHashedMessage(myTransaction, TransactionHashedMessage(myTransaction)) << endl;
    return 0;
}