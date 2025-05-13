#include "Transaction.h"
#include "Utilities.h"
#include <iostream>

#include "BlockChain.h"

using namespace std;

int main(int argc, char** argv) {

    if(argc != 4) {
        UtilitiesFunctions::getErrorMessage();
    }

    string operation = argv[1];
    string source = argv[2];
    ifstream source_input(source);
    string target = argv[3];
    ifstream target_input(target);


    if(operation == "format") {
        ofstream target_output(target);
        BlockChainDump(BlockChainLoad(source_input),target_output);
    }

    if(operation == "hash") {
        ofstream target_output(target);
        BlockChainDumpHashed(BlockChainLoad(source_input), target_output);
    }

    if(operation == "compress") {
        ofstream target_output(target);
        BlockChain tempBlockChain  = BlockChainLoad(source_input);
        BlockChainCompress(tempBlockChain);
        BlockChainDump(tempBlockChain,target_output);
    }

    if(operation == "verify") {
        if(BlockChainVerifyFile(BlockChainLoad(source_input), target_input)) {
            cout << "Verification passed" << std::endl;
        } else {
            cout << "Verification failed" << std::endl;
        }
    }

    return 0;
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
    cout << "Verification failed";
    }
}