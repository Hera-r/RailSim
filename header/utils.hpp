#ifndef UTILS_HPP
#define UTILS_HPP

#include <vector>
#include <algorithm>


template<typename T>
T* findInList(std::vector<T*>& list, T* item) {
        typename std::vector<T*>::iterator it = std::find(list.begin(), list.end(), item);
        if (it != list.end())
                return *it;
        return 0;
}


template<typename T>
T* findByName(std::vector<T*>& list, const std::string& name) {
        for (size_t i = 0; i < list.size(); ++i) {
                if (list[i]->getName() == name) {
                        return list[i];
                }
        }
        return 0;
}


#endif