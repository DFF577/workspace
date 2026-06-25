
#ifndef RGLZYCSZT_H
#define RGLZYCSZT_H

#include <cstring>
#include <string>
#include <vector>

//设置1字节对齐
#pragma pack(push, 1)

//命名空间
namespace librglzycszt {

// 检查是不是大端模式
bool is_endian_big(void);

// 枚举
enum rglzycsztCommandType {CommandRequest=0,CommandResponse=1,CommandResult=2};

// 基类
class rglzycsztBase {
public:
    rglzycsztBase(void) {}

public:
    double byteswap_double(double value, bool big_endian) {
        uint64_t temp = byteswap64(*((uint64_t*)&value), big_endian);
        return *((double*)&temp);
    }

    float byteswap_float(float value, bool big_endian) {
        uint32_t temp = byteswap64(*((uint32_t*)&value), big_endian);
        return *((float*)&temp);
    }

    uint64_t byteswap64(uint64_t value, bool big_endian) {
        if (big_endian == is_endian_big()) return value;
        return ((value >> 56) & 0xFF) | ((value >> 40) & 0xFF00) | ((value >> 24) & 0xFF0000) | ((value >> 8) & 0xFF000000) | ((value << 8) & 0xFF00000000) | ((value << 24) & 0xFF0000000000) | ((value << 40) & 0xFF000000000000) | ((value << 56) & 0xFF00000000000000);
    }

    uint32_t byteswap32(uint32_t value, bool big_endian) {
        if (big_endian == is_endian_big()) return value;
        return ((value >> 24) & 0xFF) | ((value >> 8) & 0xFF00) | ((value << 8) & 0xFF0000) | ((value << 24) & 0xFF000000);
    }

    uint16_t byteswap16(uint16_t value, bool big_endian) {
        if (big_endian == is_endian_big()) return value;
        return ((value >> 8) & 0x00FF) | ((value << 8) & 0xFF00);
    }
};

class Head: rglzycsztBase {
public:
    Head(void) {
        id17788240028041 = 0;
        sid = 0;
        rid = 0;
        num = 0;
        rand = 0;
        cmdcode = 0;
        ack = 0;
        isack = 0;
        memset(id17788240028040, 0, 8);
    }

public:
    char id17788240028040[8]; //protocolName
    uint16_t id17788240028041; //dataLength
    uint16_t sid; //sid
    uint16_t rid; //rid
    uint16_t num; //num
    uint16_t rand; //rand
    uint16_t cmdcode; //cmdcode
    uint8_t ack; //ack
    uint8_t isack; //isack
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id17788240028041 = (uint16_t)byteswap16((uint16_t)id17788240028041, big_endian);
        sid = (uint16_t)byteswap16((uint16_t)sid, big_endian);
        rid = (uint16_t)byteswap16((uint16_t)rid, big_endian);
        num = (uint16_t)byteswap16((uint16_t)num, big_endian);
        rand = (uint16_t)byteswap16((uint16_t)rand, big_endian);
        cmdcode = (uint16_t)byteswap16((uint16_t)cmdcode, big_endian);
        ack = (uint8_t)byteswap32((uint32_t)ack, big_endian);
        isack = (uint8_t)byteswap32((uint32_t)isack, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + 8);
        memcpy(&buffer[pos], id17788240028040, 8);
        pos += 8;

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id17788240028041;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = sid;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = rid;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = num;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = rand;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = cmdcode;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = ack;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = isack;
        pos += sizeof(uint8_t);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(id17788240028040, &buffer[pos], 8);
        pos += 8;

        id17788240028041 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        sid = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        rid = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        num = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        rand = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        cmdcode = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        ack = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        isack = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        // 返回结果
        return pos;
    }
};

class Tail: rglzycsztBase {
public:
    Tail(void) {
        jyh = 0;
    }

public:
    uint32_t jyh; //jyh
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        jyh = (uint32_t)byteswap32((uint32_t)jyh, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(uint32_t)));
        *(uint32_t*)&buffer[pos] = jyh;
        pos += sizeof(uint32_t);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        jyh = *(uint32_t*)&buffer[pos];
        pos += sizeof(uint32_t);

        // 返回结果
        return pos;
    }
};

class Id1779263077454: rglzycsztBase {
public:
    Id1779263077454(void) {
        id1779263269462 = 0;
        id1779263269615 = 0;
        id1779263269767 = 0;
        id1779263270206 = 0;
        id1779263270495 = 0;
        id1779263270744 = 0;
    }

public:
    uint64_t id1779263269462:8; //回路1蓄冷量
    uint64_t id1779263269615:8; //回路2蓄冷量
    uint64_t id1779263269767:8; //回路3蓄冷量
    uint64_t id1779263270206:8; //回路4蓄冷量
    uint64_t id1779263270495:8; //蓄冷量最小值
    uint64_t id1779263270744:8; //蓄冷量最大值
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779263269462 = (uint64_t)byteswap64((uint64_t)id1779263269462, big_endian);
        id1779263269615 = (uint64_t)byteswap64((uint64_t)id1779263269615, big_endian);
        id1779263269767 = (uint64_t)byteswap64((uint64_t)id1779263269767, big_endian);
        id1779263270206 = (uint64_t)byteswap64((uint64_t)id1779263270206, big_endian);
        id1779263270495 = (uint64_t)byteswap64((uint64_t)id1779263270495, big_endian);
        id1779263270744 = (uint64_t)byteswap64((uint64_t)id1779263270744, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779263077598: rglzycsztBase {
public:
    Id1779263077598(void) {
        id1779263369910 = 0;
        id1779263370162 = 0;
        id1779263370495 = 0;
        id1779263370814 = 0;
        id1779263371190 = 0;
        id1779263371582 = 0;
    }

public:
    uint64_t id1779263369910:8; //回路1剩余CG时长
    uint64_t id1779263370162:8; //回路2剩余CG时长
    uint64_t id1779263370495:8; //回路3剩余CG时长
    uint64_t id1779263370814:8; //回路4剩余CG时长
    uint64_t id1779263371190:8; //剩余CG时长最小值
    uint64_t id1779263371582:8; //剩余CG时长最大值
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779263369910 = (uint64_t)byteswap64((uint64_t)id1779263369910, big_endian);
        id1779263370162 = (uint64_t)byteswap64((uint64_t)id1779263370162, big_endian);
        id1779263370495 = (uint64_t)byteswap64((uint64_t)id1779263370495, big_endian);
        id1779263370814 = (uint64_t)byteswap64((uint64_t)id1779263370814, big_endian);
        id1779263371190 = (uint64_t)byteswap64((uint64_t)id1779263371190, big_endian);
        id1779263371582 = (uint64_t)byteswap64((uint64_t)id1779263371582, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779263518334: rglzycsztBase {
public:
    Id1779263518334(void) {
        id1779263663575 = 0;
        id1779263682567 = 0;
        id1779263682862 = 0;
        id1779263683222 = 0;
    }

public:
    uint8_t id1779263663575:1; //取热蓄冷回路1达标状态
    uint8_t id1779263682567:1; //取热蓄冷回路2达标状态
    uint8_t id1779263682862:1; //取热蓄冷回路3达标状态
    uint8_t id1779263683222:1; //取热蓄冷回路4达标状态
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779263663575 = (uint8_t)byteswap32((uint32_t)id1779263663575, big_endian);
        id1779263682567 = (uint8_t)byteswap32((uint32_t)id1779263682567, big_endian);
        id1779263682862 = (uint8_t)byteswap32((uint32_t)id1779263682862, big_endian);
        id1779263683222 = (uint8_t)byteswap32((uint32_t)id1779263683222, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779263517375: rglzycsztBase {
public:
    Id1779263517375(void) {
        id1779263664471 = 0;
        id1779263841150 = 0;
        id1779263841447 = 0;
        id1779263843871 = 0;
    }

public:
    uint8_t id1779263664471:1; //气源达标情况
    uint8_t id1779263841150:1; //舱1压差达标情况
    uint8_t id1779263841447:1; //舱2压差达标情况
    uint8_t id1779263843871:1; //舱3压差达标情况
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779263664471 = (uint8_t)byteswap32((uint32_t)id1779263664471, big_endian);
        id1779263841150 = (uint8_t)byteswap32((uint32_t)id1779263841150, big_endian);
        id1779263841447 = (uint8_t)byteswap32((uint32_t)id1779263841447, big_endian);
        id1779263843871 = (uint8_t)byteswap32((uint32_t)id1779263843871, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779263516958: rglzycsztBase {
public:
    Id1779263516958(void) {
        id1779263665831 = 0;
        id1779263924719 = 0;
        id1779263925040 = 0;
        id1779263925374 = 0;
        id1779263926759 = 0;
        id1779263927014 = 0;
        id1779263927271 = 0;
        id1779263927599 = 0;
    }

public:
    uint8_t id1779263665831:1; //取热回路1-1
    uint8_t id1779263924719:1; //取热回路1-2
    uint8_t id1779263925040:1; //取热回路1-3
    uint8_t id1779263925374:1; //取热回路1-4
    uint8_t id1779263926759:1; //取热回路2-1
    uint8_t id1779263927014:1; //取热回路2-2
    uint8_t id1779263927271:1; //取热回路2-3
    uint8_t id1779263927599:1; //取热回路2-4
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779263665831 = (uint8_t)byteswap32((uint32_t)id1779263665831, big_endian);
        id1779263924719 = (uint8_t)byteswap32((uint32_t)id1779263924719, big_endian);
        id1779263925040 = (uint8_t)byteswap32((uint32_t)id1779263925040, big_endian);
        id1779263925374 = (uint8_t)byteswap32((uint32_t)id1779263925374, big_endian);
        id1779263926759 = (uint8_t)byteswap32((uint32_t)id1779263926759, big_endian);
        id1779263927014 = (uint8_t)byteswap32((uint32_t)id1779263927014, big_endian);
        id1779263927271 = (uint8_t)byteswap32((uint32_t)id1779263927271, big_endian);
        id1779263927599 = (uint8_t)byteswap32((uint32_t)id1779263927599, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779263516478: rglzycsztBase {
public:
    Id1779263516478(void) {
        id1779263666647 = 0;
        id1779263979976 = 0;
        id1779263980359 = 0;
        id1779263980695 = 0;
        id1779263981086 = 0;
        id1779263982918 = 0;
        id1779263983102 = 0;
        id1779263983286 = 0;
    }

public:
    uint8_t id1779263666647:1; //取热回路3-1
    uint8_t id1779263979976:1; //取热回路3-2
    uint8_t id1779263980359:1; //取热回路3-3
    uint8_t id1779263980695:1; //取热回路3-4
    uint8_t id1779263981086:1; //取热回路4-1
    uint8_t id1779263982918:1; //取热回路4-2
    uint8_t id1779263983102:1; //取热回路4-3
    uint8_t id1779263983286:1; //取热回路4-4
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779263666647 = (uint8_t)byteswap32((uint32_t)id1779263666647, big_endian);
        id1779263979976 = (uint8_t)byteswap32((uint32_t)id1779263979976, big_endian);
        id1779263980359 = (uint8_t)byteswap32((uint32_t)id1779263980359, big_endian);
        id1779263980695 = (uint8_t)byteswap32((uint32_t)id1779263980695, big_endian);
        id1779263981086 = (uint8_t)byteswap32((uint32_t)id1779263981086, big_endian);
        id1779263982918 = (uint8_t)byteswap32((uint32_t)id1779263982918, big_endian);
        id1779263983102 = (uint8_t)byteswap32((uint32_t)id1779263983102, big_endian);
        id1779263983286 = (uint8_t)byteswap32((uint32_t)id1779263983286, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779263077886: rglzycsztBase {
public:
    Id1779263077886(void) {
        id1779264305479 = 0;
        id1779264305650 = 0;
        id1779264305807 = 0;
        id1779264306095 = 0;
    }

public:
    uint32_t id1779264305479:8; //舱1（GY）热效应状态
    uint32_t id1779264305650:8; //舱2（OH）控制状态
    uint32_t id1779264305807:8; //舱3（ATP）控制状态
    uint32_t id1779264306095:8; //备用4
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779264305479 = (uint32_t)byteswap32((uint32_t)id1779264305479, big_endian);
        id1779264305650 = (uint32_t)byteswap32((uint32_t)id1779264305650, big_endian);
        id1779264305807 = (uint32_t)byteswap32((uint32_t)id1779264305807, big_endian);
        id1779264306095 = (uint32_t)byteswap32((uint32_t)id1779264306095, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779263078030: rglzycsztBase {
public:
    Id1779263078030(void) {
        id1779264434584 = 0;
        id1779264435207 = 0;
        id1779264435607 = 0;
        id1779417741403 = 0;
    }

public:
    uint32_t id1779264434584:8; //当前电源供液允许模式
    uint32_t id1779264435207:8; //当前GY供液允许模式
    uint32_t id1779264435607:8; //当前蓄冷允许模式
    uint32_t id1779417741403:8; //备用5
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779264434584 = (uint32_t)byteswap32((uint32_t)id1779264434584, big_endian);
        id1779264435207 = (uint32_t)byteswap32((uint32_t)id1779264435207, big_endian);
        id1779264435607 = (uint32_t)byteswap32((uint32_t)id1779264435607, big_endian);
        id1779417741403 = (uint32_t)byteswap32((uint32_t)id1779417741403, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779263078174: rglzycsztBase {
public:
    Id1779263078174(void) {
        id1779264616839 = 0;
        id1779264617951 = 0;
        id1779264618223 = 0;
        id1779264618535 = 0;
    }

public:
    uint32_t id1779264616839:8; //全部舱
    uint32_t id1779264617951:8; //舱1（JG器）
    uint32_t id1779264618223:8; //舱2（耦合）
    uint32_t id1779264618535:8; //舱3（AXP）
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779264616839 = (uint32_t)byteswap32((uint32_t)id1779264616839, big_endian);
        id1779264617951 = (uint32_t)byteswap32((uint32_t)id1779264617951, big_endian);
        id1779264618223 = (uint32_t)byteswap32((uint32_t)id1779264618223, big_endian);
        id1779264618535 = (uint32_t)byteswap32((uint32_t)id1779264618535, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779263078327: rglzycsztBase {
public:
    Id1779263078327(void) {
        id1779264723959 = 0;
        id1779264724225 = 0;
        id1779264724439 = 0;
        id1779264724799 = 0;
    }

public:
    uint32_t id1779264723959:8; //全部舱
    uint32_t id1779264724225:8; //舱1（JG器）
    uint32_t id1779264724439:8; //舱2（耦合）
    uint32_t id1779264724799:8; //舱3（AXP）
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779264723959 = (uint32_t)byteswap32((uint32_t)id1779264723959, big_endian);
        id1779264724225 = (uint32_t)byteswap32((uint32_t)id1779264724225, big_endian);
        id1779264724439 = (uint32_t)byteswap32((uint32_t)id1779264724439, big_endian);
        id1779264724799 = (uint32_t)byteswap32((uint32_t)id1779264724799, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779263078478: rglzycsztBase {
public:
    Id1779263078478(void) {
        id1779264821264 = 0;
        id1779264821537 = 0;
        id1779264821824 = 0;
        id1779264822127 = 0;
    }

public:
    uint32_t id1779264821264:8; //取热蓄冷1工作模式
    uint32_t id1779264821537:8; //取热蓄冷2工作模式
    uint32_t id1779264821824:8; //取热蓄冷3工作模式
    uint32_t id1779264822127:8; //取热蓄冷4工作模式
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779264821264 = (uint32_t)byteswap32((uint32_t)id1779264821264, big_endian);
        id1779264821537 = (uint32_t)byteswap32((uint32_t)id1779264821537, big_endian);
        id1779264821824 = (uint32_t)byteswap32((uint32_t)id1779264821824, big_endian);
        id1779264822127 = (uint32_t)byteswap32((uint32_t)id1779264822127, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779263078622: rglzycsztBase {
public:
    Id1779263078622(void) {
        id1779264955423 = 0;
        id1779264955697 = 0;
        id1779264955992 = 0;
        id1779264956319 = 0;
    }

public:
    uint32_t id1779264955423:8; //取热蓄冷1工作状态
    uint32_t id1779264955697:8; //取热蓄冷2工作状态
    uint32_t id1779264955992:8; //取热蓄冷3工作状态
    uint32_t id1779264956319:8; //取热蓄冷4工作状态
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779264955423 = (uint32_t)byteswap32((uint32_t)id1779264955423, big_endian);
        id1779264955697 = (uint32_t)byteswap32((uint32_t)id1779264955697, big_endian);
        id1779264955992 = (uint32_t)byteswap32((uint32_t)id1779264955992, big_endian);
        id1779264956319 = (uint32_t)byteswap32((uint32_t)id1779264956319, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779263078766: rglzycsztBase {
public:
    Id1779263078766(void) {
        id1779265102199 = 0;
        id1779265102395 = 0;
        id1779265102592 = 0;
        id1779265102855 = 0;
    }

public:
    uint32_t id1779265102199:8; //低温释热1工作模式
    uint32_t id1779265102395:8; //低温释热2工作模式
    uint32_t id1779265102592:8; //低温释热3工作模式
    uint32_t id1779265102855:8; //低温释热4工作模式
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779265102199 = (uint32_t)byteswap32((uint32_t)id1779265102199, big_endian);
        id1779265102395 = (uint32_t)byteswap32((uint32_t)id1779265102395, big_endian);
        id1779265102592 = (uint32_t)byteswap32((uint32_t)id1779265102592, big_endian);
        id1779265102855 = (uint32_t)byteswap32((uint32_t)id1779265102855, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779263078918: rglzycsztBase {
public:
    Id1779263078918(void) {
        id1779265104791 = 0;
        id1779265104956 = 0;
        id1779265105119 = 0;
        id1779265105423 = 0;
    }

public:
    uint32_t id1779265104791:8; //低温释热1工作状态
    uint32_t id1779265104956:8; //低温释热2工作状态
    uint32_t id1779265105119:8; //低温释热3工作状态
    uint32_t id1779265105423:8; //低温释热4工作状态
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779265104791 = (uint32_t)byteswap32((uint32_t)id1779265104791, big_endian);
        id1779265104956 = (uint32_t)byteswap32((uint32_t)id1779265104956, big_endian);
        id1779265105119 = (uint32_t)byteswap32((uint32_t)id1779265105119, big_endian);
        id1779265105423 = (uint32_t)byteswap32((uint32_t)id1779265105423, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779263079070: rglzycsztBase {
public:
    Id1779263079070(void) {
        id1779265347960 = 0;
        id1779265348424 = 0;
        id1779265352096 = 0;
        id1779265352303 = 0;
    }

public:
    int64_t id1779265347960:16; //JGQ-1、3、5、7供液温度（QR1）
    int64_t id1779265348424:16; //JGQ-9、11、13、15供液温度（QR2）
    int64_t id1779265352096:16; //JGQ-2、4、6、8供液温度（QR3）
    int64_t id1779265352303:16; //JGQ-10、12、14、16供液温度（QR4）
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779265347960 = (int64_t)byteswap64((uint64_t)id1779265347960, big_endian);
        id1779265348424 = (int64_t)byteswap64((uint64_t)id1779265348424, big_endian);
        id1779265352096 = (int64_t)byteswap64((uint64_t)id1779265352096, big_endian);
        id1779265352303 = (int64_t)byteswap64((uint64_t)id1779265352303, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779263079222: rglzycsztBase {
public:
    Id1779263079222(void) {
        id1779265486352 = 0;
        id1779265486533 = 0;
        id1779265486735 = 0;
        id1779265487024 = 0;
    }

public:
    int64_t id1779265486352:16; //JGQ-1、3、5、7供液压力（QR1）
    int64_t id1779265486533:16; //JGQ-9、11、13、15供液压力（QR2）
    int64_t id1779265486735:16; //JGQ-2、4、6、8供液压力（QR3）
    int64_t id1779265487024:16; //JGQ-10、12、14、16供液压力（QR4）
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779265486352 = (int64_t)byteswap64((uint64_t)id1779265486352, big_endian);
        id1779265486533 = (int64_t)byteswap64((uint64_t)id1779265486533, big_endian);
        id1779265486735 = (int64_t)byteswap64((uint64_t)id1779265486735, big_endian);
        id1779265487024 = (int64_t)byteswap64((uint64_t)id1779265487024, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779263079518: rglzycsztBase {
public:
    Id1779263079518(void) {
        id1779266489464 = 0;
        id1779266489840 = 0;
        id1779266490104 = 0;
        id1779266490440 = 0;
        id1779266495104 = 0;
        id1779266495354 = 0;
        id1779266540700 = 0;
        id1779266540968 = 0;
        id1779266541273 = 0;
        id1779266541832 = 0;
        id1779266561868 = 0;
    }

public:
    uint32_t id1779266489464; //供气洁净度
    int16_t id1779266489840; //供气湿度（露点）
    int16_t id1779266490104; //预留
    uint32_t id1779266490440; //供气压力
    int16_t id1779266495104; //JGQ、OH供气温度
    int16_t id1779266495354; //ATP供气温度
    int16_t id1779266540700; //JGQ、OH供气流量
    int16_t id1779266540968; //ATP供气流量
    uint32_t id1779266541273; //JGQ压差
    uint32_t id1779266541832; //OH压差
    uint32_t id1779266561868; //ATP压差
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779266489464 = (uint32_t)byteswap32((uint32_t)id1779266489464, big_endian);
        id1779266489840 = (int16_t)byteswap16((uint16_t)id1779266489840, big_endian);
        id1779266490104 = (int16_t)byteswap16((uint16_t)id1779266490104, big_endian);
        id1779266490440 = (uint32_t)byteswap32((uint32_t)id1779266490440, big_endian);
        id1779266495104 = (int16_t)byteswap16((uint16_t)id1779266495104, big_endian);
        id1779266495354 = (int16_t)byteswap16((uint16_t)id1779266495354, big_endian);
        id1779266540700 = (int16_t)byteswap16((uint16_t)id1779266540700, big_endian);
        id1779266540968 = (int16_t)byteswap16((uint16_t)id1779266540968, big_endian);
        id1779266541273 = (uint32_t)byteswap32((uint32_t)id1779266541273, big_endian);
        id1779266541832 = (uint32_t)byteswap32((uint32_t)id1779266541832, big_endian);
        id1779266561868 = (uint32_t)byteswap32((uint32_t)id1779266561868, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(uint32_t)));
        *(uint32_t*)&buffer[pos] = id1779266489464;
        pos += sizeof(uint32_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266489840;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266490104;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint32_t)));
        *(uint32_t*)&buffer[pos] = id1779266490440;
        pos += sizeof(uint32_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266495104;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266495354;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266540700;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266540968;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint32_t)));
        *(uint32_t*)&buffer[pos] = id1779266541273;
        pos += sizeof(uint32_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint32_t)));
        *(uint32_t*)&buffer[pos] = id1779266541832;
        pos += sizeof(uint32_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint32_t)));
        *(uint32_t*)&buffer[pos] = id1779266561868;
        pos += sizeof(uint32_t);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        id1779266489464 = *(uint32_t*)&buffer[pos];
        pos += sizeof(uint32_t);

        id1779266489840 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266490104 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266490440 = *(uint32_t*)&buffer[pos];
        pos += sizeof(uint32_t);

        id1779266495104 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266495354 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266540700 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266540968 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266541273 = *(uint32_t*)&buffer[pos];
        pos += sizeof(uint32_t);

        id1779266541832 = *(uint32_t*)&buffer[pos];
        pos += sizeof(uint32_t);

        id1779266561868 = *(uint32_t*)&buffer[pos];
        pos += sizeof(uint32_t);

        // 返回结果
        return pos;
    }
};

class Id1779267569340: rglzycsztBase {
public:
    Id1779267569340(void) {
        id1779267586921 = 0;
        id1779267589152 = 0;
        id1779267589769 = 0;
        id1779267613865 = 0;
        id1779267614249 = 0;
        id1779267614529 = 0;
        id1779267614697 = 0;
        id1779267614857 = 0;
        id1779267642625 = 0;
        id1779267643113 = 0;
        id1779267643637 = 0;
        id1779267643841 = 0;
        id1779267644281 = 0;
        id1779267647065 = 0;
        id1779267647408 = 0;
        id1779267692008 = 0;
    }

public:
    uint16_t id1779267586921:1; //热控舱QR模块供液
    uint16_t id1779267589152:1; //热控舱QR模块回液
    uint16_t id1779267589769:1; //热控舱至光学舱接头
    uint16_t id1779267613865:1; //QR模块管路至热控舱管路
    uint16_t id1779267614249:1; //热控舱至光学舱管路
    uint16_t id1779267614529:1; //光学舱与热控舱接头
    uint16_t id1779267614697:1; //光学舱激光头供液管路
    uint16_t id1779267614857:1; //光学舱激光头回液管路
    uint16_t id1779267642625:1; //1-4号电源供液管路
    uint16_t id1779267643113:1; //1-4号电源回液管路
    uint16_t id1779267643637:1; //5-8号电源供液管路
    uint16_t id1779267643841:1; //5-8号电源回液管路
    uint16_t id1779267644281:1; //9-12号电源供液管路
    uint16_t id1779267647065:1; //9-12号电源回液管路
    uint16_t id1779267647408:1; //13-16号电源供液管路
    uint16_t id1779267692008:1; //13-16号电源回液管路
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779267586921 = (uint16_t)byteswap16((uint16_t)id1779267586921, big_endian);
        id1779267589152 = (uint16_t)byteswap16((uint16_t)id1779267589152, big_endian);
        id1779267589769 = (uint16_t)byteswap16((uint16_t)id1779267589769, big_endian);
        id1779267613865 = (uint16_t)byteswap16((uint16_t)id1779267613865, big_endian);
        id1779267614249 = (uint16_t)byteswap16((uint16_t)id1779267614249, big_endian);
        id1779267614529 = (uint16_t)byteswap16((uint16_t)id1779267614529, big_endian);
        id1779267614697 = (uint16_t)byteswap16((uint16_t)id1779267614697, big_endian);
        id1779267614857 = (uint16_t)byteswap16((uint16_t)id1779267614857, big_endian);
        id1779267642625 = (uint16_t)byteswap16((uint16_t)id1779267642625, big_endian);
        id1779267643113 = (uint16_t)byteswap16((uint16_t)id1779267643113, big_endian);
        id1779267643637 = (uint16_t)byteswap16((uint16_t)id1779267643637, big_endian);
        id1779267643841 = (uint16_t)byteswap16((uint16_t)id1779267643841, big_endian);
        id1779267644281 = (uint16_t)byteswap16((uint16_t)id1779267644281, big_endian);
        id1779267647065 = (uint16_t)byteswap16((uint16_t)id1779267647065, big_endian);
        id1779267647408 = (uint16_t)byteswap16((uint16_t)id1779267647408, big_endian);
        id1779267692008 = (uint16_t)byteswap16((uint16_t)id1779267692008, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779267926003: rglzycsztBase {
public:
    Id1779267926003(void) {
        id1779267946561 = 0;
        id1779267946993 = 0;
        id1779267947681 = 0;
        id1779267947881 = 0;
        id1779267948057 = 0;
        id1779267948233 = 0;
        id1779267948489 = 0;
        id1779267948709 = 0;
        id1779267948969 = 0;
        id1779267949313 = 0;
        id1779267950161 = 0;
        id1779267950409 = 0;
        id1779267950721 = 0;
        id1779267951186 = 0;
        id1779267951713 = 0;
        id1779267952153 = 0;
    }

public:
    uint16_t id1779267946561:1; //热控舱QR模块供液
    uint16_t id1779267946993:1; //热控舱QR模块回液
    uint16_t id1779267947681:1; //热控舱至光学舱接头
    uint16_t id1779267947881:1; //QR模块管路至热控舱管路
    uint16_t id1779267948057:1; //热控舱至光学舱管路
    uint16_t id1779267948233:1; //光学舱与热控舱接头
    uint16_t id1779267948489:1; //光学舱激光头供液管路
    uint16_t id1779267948709:1; //光学舱激光头回液管路
    uint16_t id1779267948969:1; //1-4号电源供液管路
    uint16_t id1779267949313:1; //1-4号电源回液管路
    uint16_t id1779267950161:1; //5-8号电源供液管路
    uint16_t id1779267950409:1; //5-8号电源回液管路
    uint16_t id1779267950721:1; //9-12号电源供液管路
    uint16_t id1779267951186:1; //9-12号电源回液管路
    uint16_t id1779267951713:1; //13-16号电源供液管路
    uint16_t id1779267952153:1; //13-16号电源回液管路
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779267946561 = (uint16_t)byteswap16((uint16_t)id1779267946561, big_endian);
        id1779267946993 = (uint16_t)byteswap16((uint16_t)id1779267946993, big_endian);
        id1779267947681 = (uint16_t)byteswap16((uint16_t)id1779267947681, big_endian);
        id1779267947881 = (uint16_t)byteswap16((uint16_t)id1779267947881, big_endian);
        id1779267948057 = (uint16_t)byteswap16((uint16_t)id1779267948057, big_endian);
        id1779267948233 = (uint16_t)byteswap16((uint16_t)id1779267948233, big_endian);
        id1779267948489 = (uint16_t)byteswap16((uint16_t)id1779267948489, big_endian);
        id1779267948709 = (uint16_t)byteswap16((uint16_t)id1779267948709, big_endian);
        id1779267948969 = (uint16_t)byteswap16((uint16_t)id1779267948969, big_endian);
        id1779267949313 = (uint16_t)byteswap16((uint16_t)id1779267949313, big_endian);
        id1779267950161 = (uint16_t)byteswap16((uint16_t)id1779267950161, big_endian);
        id1779267950409 = (uint16_t)byteswap16((uint16_t)id1779267950409, big_endian);
        id1779267950721 = (uint16_t)byteswap16((uint16_t)id1779267950721, big_endian);
        id1779267951186 = (uint16_t)byteswap16((uint16_t)id1779267951186, big_endian);
        id1779267951713 = (uint16_t)byteswap16((uint16_t)id1779267951713, big_endian);
        id1779267952153 = (uint16_t)byteswap16((uint16_t)id1779267952153, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(*this)));
        memcpy((char*)&buffer[pos], this, sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        memcpy(this, (char*)&buffer[pos], sizeof(*this));
        pos += sizeof(*this);

        // 返回结果
        return pos;
    }
};

class Id1779268222537: rglzycsztBase {
public:
    Id1779268222537(void) {
        id1779268356274 = 0;
        id1779268356467 = 0;
        id1779268356761 = 0;
        id1779268357145 = 0;
        id1779268357489 = 0;
        id1779268357713 = 0;
        id1779268357905 = 0;
        id1779268358129 = 0;
        id1779268358322 = 0;
        id1779268358554 = 0;
        id1779268358769 = 0;
        id1779268358961 = 0;
        id1779268359233 = 0;
        id1779268359497 = 0;
        id1779268359665 = 0;
        id1779268413865 = 0;
    }

public:
    uint16_t id1779268356274; //热控舱QR模块供液
    uint16_t id1779268356467; //热控舱QR模块回液
    uint16_t id1779268356761; //热控舱至光学舱接头
    uint16_t id1779268357145; //QR模块管路至热控舱管路
    uint16_t id1779268357489; //热控舱至光学舱管路
    uint16_t id1779268357713; //光学舱与热控舱接头
    uint16_t id1779268357905; //光学舱激光头供液管路
    uint16_t id1779268358129; //光学舱激光头回液管路
    uint16_t id1779268358322; //1-4号电源供液管路
    uint16_t id1779268358554; //1-4号电源回液管路
    uint16_t id1779268358769; //5-8号电源供液管路
    uint16_t id1779268358961; //5-8号电源回液管路
    uint16_t id1779268359233; //9-12号电源供液管路
    uint16_t id1779268359497; //9-12号电源回液管路
    uint16_t id1779268359665; //13-16号电源供液管路
    uint16_t id1779268413865; //13-16号电源回液管路
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779268356274 = (uint16_t)byteswap16((uint16_t)id1779268356274, big_endian);
        id1779268356467 = (uint16_t)byteswap16((uint16_t)id1779268356467, big_endian);
        id1779268356761 = (uint16_t)byteswap16((uint16_t)id1779268356761, big_endian);
        id1779268357145 = (uint16_t)byteswap16((uint16_t)id1779268357145, big_endian);
        id1779268357489 = (uint16_t)byteswap16((uint16_t)id1779268357489, big_endian);
        id1779268357713 = (uint16_t)byteswap16((uint16_t)id1779268357713, big_endian);
        id1779268357905 = (uint16_t)byteswap16((uint16_t)id1779268357905, big_endian);
        id1779268358129 = (uint16_t)byteswap16((uint16_t)id1779268358129, big_endian);
        id1779268358322 = (uint16_t)byteswap16((uint16_t)id1779268358322, big_endian);
        id1779268358554 = (uint16_t)byteswap16((uint16_t)id1779268358554, big_endian);
        id1779268358769 = (uint16_t)byteswap16((uint16_t)id1779268358769, big_endian);
        id1779268358961 = (uint16_t)byteswap16((uint16_t)id1779268358961, big_endian);
        id1779268359233 = (uint16_t)byteswap16((uint16_t)id1779268359233, big_endian);
        id1779268359497 = (uint16_t)byteswap16((uint16_t)id1779268359497, big_endian);
        id1779268359665 = (uint16_t)byteswap16((uint16_t)id1779268359665, big_endian);
        id1779268413865 = (uint16_t)byteswap16((uint16_t)id1779268413865, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779268356274;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779268356467;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779268356761;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779268357145;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779268357489;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779268357713;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779268357905;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779268358129;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779268358322;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779268358554;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779268358769;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779268358961;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779268359233;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779268359497;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779268359665;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779268413865;
        pos += sizeof(uint16_t);

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        id1779268356274 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779268356467 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779268356761 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779268357145 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779268357489 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779268357713 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779268357905 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779268358129 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779268358322 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779268358554 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779268358769 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779268358961 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779268359233 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779268359497 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779268359665 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779268413865 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        // 返回结果
        return pos;
    }
};

class Request: rglzycsztBase {
public:
    Request(void) {
        id1779263077174 = 0;
        id1779263077319 = 0;
        id1779266220953 = 0;
        id1779266228000 = 0;
        id1779266227848 = 0;
        id1779266227704 = 0;
        id1779266227545 = 0;
        id1779266227391 = 0;
        id1779266227240 = 0;
        id1779266227088 = 0;
        id1779266226945 = 0;
        id1779266226768 = 0;
        id1779266226536 = 0;
        id1779266224728 = 0;
        id1779266224368 = 0;
        id1779266223913 = 0;
        id1779266223464 = 0;
        id1779266307081 = 0;
        id1779266306783 = 0;
        id1779266325336 = 0;
        id1779266324880 = 0;
        id1779266223032 = 0;
        memset(id1779267804734, 0, 48);
        memset(id1779268521905, 0, 48);
    }

public:
    uint64_t id1779263077174; //时间戳
    uint32_t id1779263077319; //漏液检测结果
    Id1779263077454 id1779263077454;
    Id1779263077598 id1779263077598;
    Id1779263518334 id1779263518334;
    Id1779263517375 id1779263517375;
    Id1779263516958 id1779263516958;
    Id1779263516478 id1779263516478;
    Id1779263077886 id1779263077886;
    Id1779263078030 id1779263078030;
    Id1779263078174 id1779263078174;
    Id1779263078327 id1779263078327;
    Id1779263078478 id1779263078478;
    Id1779263078622 id1779263078622;
    Id1779263078766 id1779263078766;
    Id1779263078918 id1779263078918;
    Id1779263079070 id1779263079070;
    Id1779263079222 id1779263079222;
    int16_t id1779266220953; //JGQ-1P流量（QR1-1）
    int16_t id1779266228000; //JGQ-3S流量（QR1-2）
    int16_t id1779266227848; //GJQ-5P流量（QR1-3）
    int16_t id1779266227704; //GJQ-7S流量（QR1-4）
    int16_t id1779266227545; //GJQ-9P流量（QR2-1）
    int16_t id1779266227391; //GJQ-11S流量（QR2-2）
    int16_t id1779266227240; //GJQ-13P流量（QR2-3）
    int16_t id1779266227088; //GJQ-15S流量（QR2-4）
    int16_t id1779266226945; //GJQ-2S流量（QR3-1）
    int16_t id1779266226768; //GJQ-4P流量（QR3-2）
    int16_t id1779266226536; //GJQ-6S流量（QR3-3）
    int16_t id1779266224728; //GJQ-8P流量（QR3-4）
    int16_t id1779266224368; //GJQ-10P流量（QR4-1）
    int16_t id1779266223913; //GJQ-12S流量（QR4-2）
    int16_t id1779266223464; //GJQ-14P流量（QR4-3）
    int16_t id1779266307081; //GJQ-16S流量（QR4-4）
    int16_t id1779266306783; //5、6、7、8号电源流量（QR1-5）
    int16_t id1779266325336; //1、2、3、4号电源流量（QR2-5）
    int16_t id1779266324880; //9、10、11、12号电源流量（QR3-5）
    int16_t id1779266223032; //13、14、15、16号流量（QR4-5）
    std::vector<Id1779263079518> id1779263079518; //RXY内通道环控参数数组
    Id1779267569340 id1779267569340;
    char id1779267804734[48]; //预留1
    Id1779267926003 id1779267926003;
    char id1779268521905[48]; //预留2
    std::vector<Id1779268222537> id1779268222537; //漏液距离数组
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779263077174 = (uint64_t)byteswap64((uint64_t)id1779263077174, big_endian);
        id1779263077319 = (uint32_t)byteswap32((uint32_t)id1779263077319, big_endian);
        id1779266220953 = (int16_t)byteswap16((uint16_t)id1779266220953, big_endian);
        id1779266228000 = (int16_t)byteswap16((uint16_t)id1779266228000, big_endian);
        id1779266227848 = (int16_t)byteswap16((uint16_t)id1779266227848, big_endian);
        id1779266227704 = (int16_t)byteswap16((uint16_t)id1779266227704, big_endian);
        id1779266227545 = (int16_t)byteswap16((uint16_t)id1779266227545, big_endian);
        id1779266227391 = (int16_t)byteswap16((uint16_t)id1779266227391, big_endian);
        id1779266227240 = (int16_t)byteswap16((uint16_t)id1779266227240, big_endian);
        id1779266227088 = (int16_t)byteswap16((uint16_t)id1779266227088, big_endian);
        id1779266226945 = (int16_t)byteswap16((uint16_t)id1779266226945, big_endian);
        id1779266226768 = (int16_t)byteswap16((uint16_t)id1779266226768, big_endian);
        id1779266226536 = (int16_t)byteswap16((uint16_t)id1779266226536, big_endian);
        id1779266224728 = (int16_t)byteswap16((uint16_t)id1779266224728, big_endian);
        id1779266224368 = (int16_t)byteswap16((uint16_t)id1779266224368, big_endian);
        id1779266223913 = (int16_t)byteswap16((uint16_t)id1779266223913, big_endian);
        id1779266223464 = (int16_t)byteswap16((uint16_t)id1779266223464, big_endian);
        id1779266307081 = (int16_t)byteswap16((uint16_t)id1779266307081, big_endian);
        id1779266306783 = (int16_t)byteswap16((uint16_t)id1779266306783, big_endian);
        id1779266325336 = (int16_t)byteswap16((uint16_t)id1779266325336, big_endian);
        id1779266324880 = (int16_t)byteswap16((uint16_t)id1779266324880, big_endian);
        id1779266223032 = (int16_t)byteswap16((uint16_t)id1779266223032, big_endian);
        for (size_t i = 0; i < id1779263079518.size(); i++) {id1779263079518[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779268222537.size(); i++) {id1779268222537[i].set_endian(big_endian);}
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(uint64_t)));
        *(uint64_t*)&buffer[pos] = id1779263077174;
        pos += sizeof(uint64_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint32_t)));
        *(uint32_t*)&buffer[pos] = id1779263077319;
        pos += sizeof(uint32_t);

        // 结构体序列化
        std::vector<char> temp_id1779263077454 = id1779263077454.serialize();
        buffer.resize(buffer.size() + temp_id1779263077454.size());
        memcpy(&buffer[pos], temp_id1779263077454.data(), temp_id1779263077454.size());
        pos += temp_id1779263077454.size();

        // 结构体序列化
        std::vector<char> temp_id1779263077598 = id1779263077598.serialize();
        buffer.resize(buffer.size() + temp_id1779263077598.size());
        memcpy(&buffer[pos], temp_id1779263077598.data(), temp_id1779263077598.size());
        pos += temp_id1779263077598.size();

        // 结构体序列化
        std::vector<char> temp_id1779263518334 = id1779263518334.serialize();
        buffer.resize(buffer.size() + temp_id1779263518334.size());
        memcpy(&buffer[pos], temp_id1779263518334.data(), temp_id1779263518334.size());
        pos += temp_id1779263518334.size();

        // 结构体序列化
        std::vector<char> temp_id1779263517375 = id1779263517375.serialize();
        buffer.resize(buffer.size() + temp_id1779263517375.size());
        memcpy(&buffer[pos], temp_id1779263517375.data(), temp_id1779263517375.size());
        pos += temp_id1779263517375.size();

        // 结构体序列化
        std::vector<char> temp_id1779263516958 = id1779263516958.serialize();
        buffer.resize(buffer.size() + temp_id1779263516958.size());
        memcpy(&buffer[pos], temp_id1779263516958.data(), temp_id1779263516958.size());
        pos += temp_id1779263516958.size();

        // 结构体序列化
        std::vector<char> temp_id1779263516478 = id1779263516478.serialize();
        buffer.resize(buffer.size() + temp_id1779263516478.size());
        memcpy(&buffer[pos], temp_id1779263516478.data(), temp_id1779263516478.size());
        pos += temp_id1779263516478.size();

        // 结构体序列化
        std::vector<char> temp_id1779263077886 = id1779263077886.serialize();
        buffer.resize(buffer.size() + temp_id1779263077886.size());
        memcpy(&buffer[pos], temp_id1779263077886.data(), temp_id1779263077886.size());
        pos += temp_id1779263077886.size();

        // 结构体序列化
        std::vector<char> temp_id1779263078030 = id1779263078030.serialize();
        buffer.resize(buffer.size() + temp_id1779263078030.size());
        memcpy(&buffer[pos], temp_id1779263078030.data(), temp_id1779263078030.size());
        pos += temp_id1779263078030.size();

        // 结构体序列化
        std::vector<char> temp_id1779263078174 = id1779263078174.serialize();
        buffer.resize(buffer.size() + temp_id1779263078174.size());
        memcpy(&buffer[pos], temp_id1779263078174.data(), temp_id1779263078174.size());
        pos += temp_id1779263078174.size();

        // 结构体序列化
        std::vector<char> temp_id1779263078327 = id1779263078327.serialize();
        buffer.resize(buffer.size() + temp_id1779263078327.size());
        memcpy(&buffer[pos], temp_id1779263078327.data(), temp_id1779263078327.size());
        pos += temp_id1779263078327.size();

        // 结构体序列化
        std::vector<char> temp_id1779263078478 = id1779263078478.serialize();
        buffer.resize(buffer.size() + temp_id1779263078478.size());
        memcpy(&buffer[pos], temp_id1779263078478.data(), temp_id1779263078478.size());
        pos += temp_id1779263078478.size();

        // 结构体序列化
        std::vector<char> temp_id1779263078622 = id1779263078622.serialize();
        buffer.resize(buffer.size() + temp_id1779263078622.size());
        memcpy(&buffer[pos], temp_id1779263078622.data(), temp_id1779263078622.size());
        pos += temp_id1779263078622.size();

        // 结构体序列化
        std::vector<char> temp_id1779263078766 = id1779263078766.serialize();
        buffer.resize(buffer.size() + temp_id1779263078766.size());
        memcpy(&buffer[pos], temp_id1779263078766.data(), temp_id1779263078766.size());
        pos += temp_id1779263078766.size();

        // 结构体序列化
        std::vector<char> temp_id1779263078918 = id1779263078918.serialize();
        buffer.resize(buffer.size() + temp_id1779263078918.size());
        memcpy(&buffer[pos], temp_id1779263078918.data(), temp_id1779263078918.size());
        pos += temp_id1779263078918.size();

        // 结构体序列化
        std::vector<char> temp_id1779263079070 = id1779263079070.serialize();
        buffer.resize(buffer.size() + temp_id1779263079070.size());
        memcpy(&buffer[pos], temp_id1779263079070.data(), temp_id1779263079070.size());
        pos += temp_id1779263079070.size();

        // 结构体序列化
        std::vector<char> temp_id1779263079222 = id1779263079222.serialize();
        buffer.resize(buffer.size() + temp_id1779263079222.size());
        memcpy(&buffer[pos], temp_id1779263079222.data(), temp_id1779263079222.size());
        pos += temp_id1779263079222.size();

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266220953;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266228000;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266227848;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266227704;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266227545;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266227391;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266227240;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266227088;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266226945;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266226768;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266226536;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266224728;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266224368;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266223913;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266223464;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266307081;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266306783;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266325336;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266324880;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779266223032;
        pos += sizeof(int16_t);

        // 数组序列化
        for (size_t i = 0; i < id1779263079518.size(); i++) {
            std::vector<char> temp = id1779263079518[i].serialize();
            buffer.resize(buffer.size() + temp.size());
            memcpy(&buffer[pos], temp.data(), temp.size());
            pos += temp.size();
        }

        // 结构体序列化
        std::vector<char> temp_id1779267569340 = id1779267569340.serialize();
        buffer.resize(buffer.size() + temp_id1779267569340.size());
        memcpy(&buffer[pos], temp_id1779267569340.data(), temp_id1779267569340.size());
        pos += temp_id1779267569340.size();

        buffer.resize(buffer.size() + 48);
        memcpy(&buffer[pos], id1779267804734, 48);
        pos += 48;

        // 结构体序列化
        std::vector<char> temp_id1779267926003 = id1779267926003.serialize();
        buffer.resize(buffer.size() + temp_id1779267926003.size());
        memcpy(&buffer[pos], temp_id1779267926003.data(), temp_id1779267926003.size());
        pos += temp_id1779267926003.size();

        buffer.resize(buffer.size() + 48);
        memcpy(&buffer[pos], id1779268521905, 48);
        pos += 48;

        // 数组序列化
        for (size_t i = 0; i < id1779268222537.size(); i++) {
            std::vector<char> temp = id1779268222537[i].serialize();
            buffer.resize(buffer.size() + temp.size());
            memcpy(&buffer[pos], temp.data(), temp.size());
            pos += temp.size();
        }

        // 返回结果
        return buffer;
    }

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {
        // 初始化缓冲区起始位置
        size_t pos = 0;

        // 反序列化
        id1779263077174 = *(uint64_t*)&buffer[pos];
        pos += sizeof(uint64_t);

        id1779263077319 = *(uint32_t*)&buffer[pos];
        pos += sizeof(uint32_t);

        // 结构体反序列化
        pos += id1779263077454.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779263077598.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779263518334.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779263517375.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779263516958.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779263516478.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779263077886.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779263078030.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779263078174.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779263078327.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779263078478.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779263078622.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779263078766.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779263078918.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779263079070.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779263079222.deserialize(&buffer[pos], size - pos);

        id1779266220953 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266228000 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266227848 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266227704 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266227545 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266227391 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266227240 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266227088 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266226945 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266226768 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266226536 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266224728 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266224368 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266223913 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266223464 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266307081 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266306783 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266325336 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266324880 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779266223032 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        // 初始化数组大小
        id1779263079518.resize(16);

        // 数组反序列化
        for (size_t i = 0; i < id1779263079518.size(); i++) {
            pos += id1779263079518[i].deserialize(&buffer[pos], size - pos);
        }

        // 结构体反序列化
        pos += id1779267569340.deserialize(&buffer[pos], size - pos);

        memcpy(id1779267804734, &buffer[pos], 48);
        pos += 48;

        // 结构体反序列化
        pos += id1779267926003.deserialize(&buffer[pos], size - pos);

        memcpy(id1779268521905, &buffer[pos], 48);
        pos += 48;

        // 初始化数组大小
        id1779268222537.resize(16);

        // 数组反序列化
        for (size_t i = 0; i < id1779268222537.size(); i++) {
            pos += id1779268222537[i].deserialize(&buffer[pos], size - pos);
        }

        // 返回结果
        return pos;
    }
};

class Response: rglzycsztBase {
public:
    Response(void) {}

public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {}

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {return std::vector<char>();}

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {return 0;}
};

class Result: rglzycsztBase {
public:
    Result(void) {}

public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {}

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {return std::vector<char>();}

    /// @brief 反序列化对象
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    /// @return 已处理的字节数
    size_t deserialize(const char* buffer, size_t size) {return 0;}
};

// 类名
class rglzycszt
{
public:
    Response m_response;
    Request m_request;
    Result m_result;

protected:
    // 计算校验和
    static int32_t checksum(const char* ibuf, size_t ilen);

public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    /// @return 改变大小端后的对象
    rglzycszt set_endian(bool big_endian);

    /// @brief 序列化对象
    /// @param command_type 数据类型
    /// @return 序列化缓冲区
    std::vector<char> serialize(rglzycsztCommandType command_type, bool big_endian);

    /// @brief 反序列化对象
    /// @param command_type 数据类型
    /// @param big_endian 是否为大端模式
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    void deserialize(rglzycsztCommandType command_type, bool big_endian, const char* buffer, size_t size);

    /// @brief 打包
    /// @param command_type 数据类型
    /// @param head 头部，返回时会设置head中的datalen字段
    /// @param tail 尾部
    /// @param big_endian 是否为大端模式
    /// @return 打包后的数据缓冲区
    virtual std::vector<char> command_pack(rglzycsztCommandType command_type, Head& head, Tail& tail, bool big_endian);

    /// @brief 解包
    /// @param command_type 数据类型
    /// @param head 头部
    /// @param tail 尾部
    /// @param buffer 输入缓冲区
    /// @param size 输入缓冲区大小
    /// @param big_endian 是否为大端模式
    /// @return 是否解包成功
    virtual bool command_unpack(rglzycsztCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};

// 发送者
class rglzycsztSender: public rglzycszt
{
public:
    /// @brief 打包
    /// @param head 头部，返回时会设置head中的datalen字段
    /// @param tail 尾部
    /// @param big_endian 是否为大端模式
    /// @return 打包后的数据缓冲区
    std::vector<char> pack(Head& head, Tail& tail, bool big_endian);

    /// @brief 打包
    /// @param command_type 数据类型
    /// @param head 头部，返回时会设置head中的datalen字段
    /// @param tail 尾部
    /// @param big_endian 是否为大端模式
    /// @return 打包后的数据缓冲区
    std::vector<char> pack(rglzycsztCommandType command_type, Head& head, Tail& tail, bool big_endian);

    /// @brief 解包
    /// @param command_type 数据类型
    /// @param head 头部
    /// @param tail 尾部
    /// @param buffer 输入缓冲区
    /// @param size 输入缓冲区大小
    /// @param big_endian 是否为大端模式
    /// @return 是否解包成功
    bool unpack(rglzycsztCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};

// 接收者
class rglzycsztRecvier: public rglzycszt
{
public:
    /// @brief 打包
    /// @param head 头部，返回时会设置head中的datalen字段
    /// @param tail 尾部
    /// @param big_endian 是否为大端模式
    /// @return 打包后的数据缓冲区
    std::vector<char> pack(Head& head, Tail& tail, bool big_endian);

    /// @brief 打包
    /// @param command_type 数据类型
    /// @param head 头部，返回时会设置head中的datalen字段
    /// @param tail 尾部
    /// @param big_endian 是否为大端模式
    /// @return 打包后的数据缓冲区
    std::vector<char> pack(rglzycsztCommandType command_type, Head& head, Tail& tail, bool big_endian);

    /// @brief 解包
    /// @param head 头部
    /// @param tail 尾部
    /// @param buffer 输入缓冲区
    /// @param size 输入缓冲区大小
    /// @param big_endian 是否为大端模式
    /// @return 是否解包成功
    bool unpack(Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);

    /// @brief 解包
    /// @param command_type 数据类型
    /// @param head 头部
    /// @param tail 尾部
    /// @param buffer 输入缓冲区
    /// @param size 输入缓冲区大小
    /// @param big_endian 是否为大端模式
    /// @return 是否解包成功
    bool unpack(rglzycsztCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};
}

//恢复字节对齐方式
#pragma pack(pop)

#endif
    