#include <chrono>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

int binarySearch(const vector<string>& words, const string& key) {
    int left = 0, right = static_cast<int>(words.size()) - 1;
    // делим интервал пополам
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (words[mid] == key)
            return mid;
        if (words[mid] < key)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

class HashTable {
    vector<vector<pair<int, string>>> buckets;

    size_t index(int key) const {
        auto size = static_cast<long long>(buckets.size());
        return static_cast<size_t>((key % size + size) % size);
    }

public:
    explicit HashTable(size_t size) : buckets(size == 0 ? 1 : size) {}

    // коллизии хранятся цепочкой
    void put(int key, const string& value) {
        auto& bucket = buckets[index(key)];
        for (auto& item : bucket)
            if (item.first == key) {
                item.second = value;
                return;
            }
        bucket.push_back({key, value});
    }

    const string* find(int key) const {
        for (const auto& item : buckets[index(key)])
            if (item.first == key)
                return &item.second;
        return nullptr;
    }

    bool remove(int key) {
        auto& bucket = buckets[index(key)];
        for (auto it = bucket.begin(); it != bucket.end(); ++it)
            if (it->first == key) {
                bucket.erase(it);
                return true;
            }
        return false;
    }
};

int main() {
    vector<string> words = {"apple", "boat", "cat", "dog"};
    cout << "cat: " << binarySearch(words, "cat") << " fox: " << binarySearch(words, "fox") << '\n';
    HashTable sample(3);
    sample.put(1, "One");
    sample.put(4, "Four");
    sample.put(-2, "Minus two");
    sample.put(4, "Updated");
    sample.remove(1);
    cout << "Collision: " << *sample.find(4) << ", " << *sample.find(-2)
         << ", removed: " << (sample.find(1) == nullptr) << '\n';

    cout << "Size Binary Hash Hits\n";
    for (int n : {1000, 10000, 100000}) {
        vector<string> queries, keys;
        HashTable table(n * 2 + 1);
        for (int i = 0; i < n * 2; ++i) {
            queries.push_back(to_string(1000000 + i));
            if (i % 2 == 0) {
                keys.push_back(queries.back());
                table.put(i, keys.back());
            }
        }
        int hits = 0, hashHits = 0;
        auto start = chrono::steady_clock::now();
        for (const auto& key : queries)
            hits += binarySearch(keys, key) >= 0;
        auto mid = chrono::steady_clock::now();
        for (int i = 0; i < n * 2; ++i)
            hashHits += table.find(i) != nullptr;
        auto end = chrono::steady_clock::now();
        if (hits != n || hashHits != n)
            return 1;
        cout << n << ' ' << chrono::duration_cast<chrono::microseconds>(mid - start).count() << "us "
             << chrono::duration_cast<chrono::microseconds>(end - mid).count() << "us " << hits << '\n';
    }
}
