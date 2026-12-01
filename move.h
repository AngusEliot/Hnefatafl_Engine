#pragma once

using u8 = unsigned char;

struct move {
    u8 start{};
    u8 end{};
    u8 caps{};


    move(const int s, const int e, const u8 c) {
        start=static_cast<u8>(s);
        end=static_cast<u8>(e);
        caps=c;
    }

    [[nodiscard]] bool capture(const int direction) const {
        return caps&(1<<direction);
    }
};