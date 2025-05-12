#include "Transaction.h"
#include "Utilities.h"
#include <iostream>

#include "BlockChain.h"

using namespace std;

int main() {
}

void format(std::ifstream& source, std::ofstream& target) {
    BlockChain tempBlockChain  = BlockChainLoad(source);
    BlockChainDump(tempBlockChain,target);
}

void hash(std::ifstream& source, std::ofstream& target) {
    BlockChain tempBlockChain  = BlockChainLoad(source);
    BlockChainDumpHashed(tempBlockChain, target);
}

void compress(std::ifstream& source, std::ofstream& target) {
    BlockChain tempBlockChain  = BlockChainLoad(source);
    BlockChainCompress(tempBlockChain);
    BlockChainDump(tempBlockChain,target);
}

void verify(std::ifstream& source, std::ifstream& target) {
    BlockChain tempBlockChain  = BlockChainLoad(source);
    if(BlockChainVerifyFile(tempBlockChain, target)) {
        cout << "Verification passed";
    } else {
    cout << "Verification failed"
    }
}