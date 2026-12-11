#pragma once

using u8 = unsigned char;

static constexpr std::array<int, 16> NCAP_MAP{
    0,
    1,
    1,
    2,
    1,
    2,
    2,
    3,
    1,
    2,
    2,
    3,
    2,
    3,
    3,
    4
};

/*
 * Caps can be
 * 0000 0
 * 0001 1
 * 0010 1
 * 0011 2
 * 0100 1
 * 0101 2
 * 0110 2
 * 0111 3
 * 1000 1
 * 1001 2
 * 1010 2
 * 1011 3
 * 1100 2
 * 1101 3
 * 1110 3
 * 1111 4
 */


//maybe add 'side' and 'piece moved?'
//start,end,caps,side,isking

struct move {
    u8 start{};
    u8 end{};
    u8 caps{};
    u8 flags{}; //has isking, and side

    move(const int s, const int e, const u8 c, const u8 f) {
        start = static_cast<u8>(s);
        end = static_cast<u8>(e);
        caps = c;
        flags = f;
    }

    [[nodiscard]] constexpr bool capture(const int direction) const {
        return caps & (1 << direction);
    }

    [[nodiscard]] int ncaps() const {
        return NCAP_MAP[caps];
    }

    [[nodiscard]] int side() const {
        return flags&0b1;
    }

    [[nodiscard]] int is_king() const {
        return flags&0b10;
    }
};

