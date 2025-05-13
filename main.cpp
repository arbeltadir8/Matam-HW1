#include "Transaction.h"
#include "Utilities.h"
#include <iostream>

#include "BlockChain.h"

using namespace std;

int main(int argc, char** argv) {

    if(argc != 4) {
        cout << UtilitiesFunctions::getErrorMessage() << endl;
        return 0;
    }

    string operation = argv[1];
    string source = argv[2];
    ifstream source_input(source);
    string target = argv[3];
    ifstream target_input(target);


    if(operation == "format") {
        ofstream target_output(target);
        BlockChainDump(BlockChainLoad(source_input),target_output);

    }else if(operation == "hash") {
        ofstream target_output(target);
        BlockChainDumpHashed(BlockChainLoad(source_input), target_output);

    }else if(operation == "compress") {
        ofstream target_output(target);
        BlockChain tempBlockChain  = BlockChainLoad(source_input);
        BlockChainCompress(tempBlockChain);
        BlockChainDump(tempBlockChain,target_output);

    }else if(operation == "verify") {
        if(BlockChainVerifyFile(BlockChainLoad(source_input), target_input)) {
            cout << "Verification passed" << std::endl;
        } else {
            cout << "Verification failed" << std::endl;
        }
    } else {
        cout << UtilitiesFunctions::getErrorMessage() << endl;
        return 0;
    }

    return 0;
}
