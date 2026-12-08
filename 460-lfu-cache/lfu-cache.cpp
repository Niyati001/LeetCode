class LFUCache {
public:
    int capacity;
    int minFreq;

    unordered_map<int, int> keyToVal;
    unordered_map<int, int> keyToFreq;

    // Frequency-> list of keys
    // Front= most recently used
    // Back= least recently used
    unordered_map<int, list<int>> freqList;
    unordered_map<int, list<int>::iterator> keyToIter;

    LFUCache(int capacity) {
        this->capacity= capacity;
        minFreq = 0;
    }

    void updateFreq(int key) {
        int freq= keyToFreq[key];
        freqList[freq].erase(keyToIter[key]);

        if(freqList[freq].empty()){
            freqList.erase(freq);

            if (minFreq== freq) 
                minFreq++;
        }

        keyToFreq[key]++;

        int newFreq= keyToFreq[key];
        freqList[newFreq].push_front(key);

        keyToIter[key]= freqList[newFreq].begin();
    }

    int get(int key) {
        if(keyToVal.find(key)== keyToVal.end()) 
            return -1;

        updateFreq(key);

        return keyToVal[key];
    }

    void put(int key, int value){
        if(capacity== 0) 
            return;

        if(keyToVal.find(key)!= keyToVal.end()){
            keyToVal[key]= value;
            updateFreq(key);

            return;
        }

        if(keyToVal.size()== capacity){
            int keyToRemove= freqList[minFreq].back();

            freqList[minFreq].pop_back();

            keyToVal.erase(keyToRemove);
            keyToFreq.erase(keyToRemove);
            keyToIter.erase(keyToRemove);
        }

        keyToVal[key]= value;
        keyToFreq[key]= 1;

        freqList[1].push_front(key);
        keyToIter[key]= freqList[1].begin();

        minFreq= 1;
    }
};

/**
 * Your LFUCache object will be instantiated and called as such:
 * LFUCache* obj = new LFUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */