#include "ListNode.h"
#include <filesystem>

int main(int argc, char* argv[]){
    if(argc < 3){
        return 1;
    }
    std::filesystem::path i_path(argv[1]);
    std::filesystem::path o_path(argv[2]);
    ListNode* node = LoadFile(i_path);
    if(!node){
        return 1;
    }
    SaveFile(node, o_path);
}