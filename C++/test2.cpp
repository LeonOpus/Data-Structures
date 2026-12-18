/*
运用你所掌握的数据结构，设计和实现一个 LRU (最近最少使用) 缓存机制。
它应该支持以下操作： 获取数据 get 和 写入数据 set 。
key 和 value 均为 string 类型

获取数据 get：
  如果关键字 (key) 存在于缓存中，则获取关键字的值并返回0，否则返回-1

写入数据 set：
  如果关键字已经存在，则变更其数据值
  如果关键字不存在，则插入该组「关键字/值」
  当缓存容量达到上限时，它应该在写入新数据之前删除最久未使用的数据值，从而为新的数据值留出空间
*/
#include <iostream>
#include <list>
#include <string>
#include <unordered_map>

using namespace std;

class LRUCache
{
private:
    int capacity;
    // 双向链表按“最近使用 -> 最久未使用”排序，存储 (key, value)
    list<pair<string, string>> cacheList;
    // 哈希表：key -> 链表节点迭代器，实现 O(1) 定位
    unordered_map<string, list<pair<string, string>>::iterator> keyMap;

public:
    explicit LRUCache(int cap) : capacity(cap) {}

    string get(const string &key)
    {
        auto it = keyMap.find(key);
        if (it == keyMap.end())
        {
            return "-1"; // 未命中；若题目规定返回空串可改为 ""
        }
        // 将命中的节点移动到链表头部（表示刚刚使用过）
        cacheList.splice(cacheList.begin(), cacheList, it->second);
        return it->second->second;
    }

    void set(const string &key, const string &value)
    {
        if (capacity <= 0)
        {
            return;
        }

        auto it = keyMap.find(key);
        if (it != keyMap.end())
        {
            // key 已存在：更新 value，并移动到链表头部
            it->second->second = value;
            cacheList.splice(cacheList.begin(), cacheList, it->second);
            return;
        }

        // key 不存在且已达容量上限：淘汰链表尾部最久未使用的元素
        if ((int)cacheList.size() == capacity)
        {
            const string &oldestKey = cacheList.back().first;
            keyMap.erase(oldestKey);
            cacheList.pop_back();
        }

        // 插入新节点到链表头部，并记录迭代器
        cacheList.emplace_front(key, value);
        keyMap[key] = cacheList.begin();
    }
};

int main()
{
    LRUCache lru(2);
    lru.set("a", "1");
    lru.set("b", "2");
    cout << lru.get("a") << endl; // 输出 1，同时 "a" 变为最近使用
    lru.set("c", "3");            // 容量满，淘汰最久未使用的 "b"
    cout << lru.get("b") << endl; // 输出 -1
    cout << lru.get("c") << endl; // 输出 3
    lru.set("a", "10");           // 更新已有 key "a"，并移到头部
    lru.set("d", "4");            // 淘汰 "c"
    cout << lru.get("c") << endl; // 输出 -1
    cout << lru.get("a") << endl; // 输出 10
    cout << lru.get("d") << endl; // 输出 4
    return 0;
}