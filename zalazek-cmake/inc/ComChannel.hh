#ifndef COMCHANNEL_HH
#define COMCHANNEL_HH

#include <iostream>
#include <mutex>
#include <string>

class ComChannel {
    std::mutex _Guard;

public:
    ComChannel() = default;
    ~ComChannel() = default;

    void LockAccess() { _Guard.lock(); }
    void UnlockAccess() { _Guard.unlock(); }

    void Send(const std::string& Message) {
        std::lock_guard<std::mutex> lock(_Guard);
        std::cout << Message << std::endl;
    }
};

#endif