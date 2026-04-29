#pragma once
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using Path = std::filesystem::path;

struct ListNode{
    ListNode* prev = nullptr;
    ListNode* next = nullptr;
    ListNode* rand = nullptr;
    std::string data;
};

inline std::pair<std::string, int> GetData(const std::string& line){
    size_t start = line.find_first_not_of(" ");
    size_t end = line.find_first_of(";");
    std::string data = line.substr(start, end - start);
    int rand = std::stoi(line.substr(end + 1/*, line.size() - end*/));
    return {data, rand};
}

inline void SaveFile(ListNode* node, const Path& path){
    std::ofstream ofs(path, std::ios::binary);
    std::vector<ListNode*> nodes;
    std::unordered_map<ListNode*, int> node_to_index;
    ListNode* current_node = node;
    while(current_node != nullptr){
        node_to_index[current_node] = static_cast<int>(nodes.size());
        nodes.push_back(current_node);
        current_node = current_node->next;
    }

    int nodes_count = static_cast<int>(nodes.size());
    ofs.write(reinterpret_cast<const char*>(&nodes_count), sizeof(nodes_count));

    for(const ListNode* c_node : nodes){
        size_t data_size = c_node->data.size();
        ofs.write(reinterpret_cast<const char*>(&data_size), sizeof(data_size));

        ofs.write(c_node->data.data(), data_size);

        int rand = c_node->rand == nullptr ? -1 : node_to_index[c_node->rand];
        ofs.write(reinterpret_cast<const char*>(&rand), sizeof(rand));
    }
}   

inline ListNode* LoadFile(const Path& path) {
    std::ifstream inf(path);
    if (!inf.is_open()) return nullptr;
    std::vector<int> rands;
    std::vector<ListNode*> cache;
    std::string line;
    while(std::getline(inf, line)){
        if(line.empty()){
            continue;
        }
        auto[data, rand] = GetData(line);
        ListNode* new_node = new ListNode();
        new_node->data = data;
        if(!cache.empty()){
            new_node->prev = cache.back();
            cache.back()->next = new_node;
        }
        rands.push_back(rand);
        cache.push_back(new_node);
    }
    if(cache.empty()){
        return nullptr;
    }
    for(size_t i = 0; i < rands.size(); ++i){
        if(rands[i] != -1 && rands[i] < cache.size()){
            cache[i]->rand = cache[rands[i]];
        }
    }
    return cache.front();
}