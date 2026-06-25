
#ifndef DQYCLZYCS_H
#define DQYCLZYCS_H

#include <cstring>
#include <string>
#include <vector>

//设置1字节对齐
#pragma pack(push, 1)

//命名空间
namespace libdqyclzycs {

// 检查是不是大端模式
bool is_endian_big(void);

// 枚举
enum dqyclzycsCommandType {CommandRequest=0,CommandResponse=1,CommandResult=2};

// 基类
class dqyclzycsBase {
public:
    dqyclzycsBase(void) {}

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

class Head: dqyclzycsBase {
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

class Tail: dqyclzycsBase {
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

class Id1779255395154: dqyclzycsBase {
public:
    Id1779255395154(void) {
        id1779256009890 = 0;
    }

public:
    float id1779256009890; //高度
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779256009890 = (float)byteswap_float((float)id1779256009890, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779256009890;
        pos += sizeof(float);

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
        id1779256009890 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779255395298: dqyclzycsBase {
public:
    Id1779255395298(void) {
        id1779256008635 = 0;
    }

public:
    float id1779256008635; //消光系数
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779256008635 = (float)byteswap_float((float)id1779256008635, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779256008635;
        pos += sizeof(float);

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
        id1779256008635 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779255395442: dqyclzycsBase {
public:
    Id1779255395442(void) {
        id1779256007594 = 0;
    }

public:
    float id1779256007594; //高度
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779256007594 = (float)byteswap_float((float)id1779256007594, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779256007594;
        pos += sizeof(float);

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
        id1779256007594 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779255395586: dqyclzycsBase {
public:
    Id1779255395586(void) {
        id1779256006882 = 0;
    }

public:
    float id1779256006882; //风向
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779256006882 = (float)byteswap_float((float)id1779256006882, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779256006882;
        pos += sizeof(float);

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
        id1779256006882 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779255395730: dqyclzycsBase {
public:
    Id1779255395730(void) {
        id1779256006026 = 0;
    }

public:
    float id1779256006026; //风速
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779256006026 = (float)byteswap_float((float)id1779256006026, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779256006026;
        pos += sizeof(float);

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
        id1779256006026 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779255395866: dqyclzycsBase {
public:
    Id1779255395866(void) {
        id1779256004635 = 0;
    }

public:
    float id1779256004635; //风向
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779256004635 = (float)byteswap_float((float)id1779256004635, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779256004635;
        pos += sizeof(float);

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
        id1779256004635 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779255396010: dqyclzycsBase {
public:
    Id1779255396010(void) {
        id1779256003362 = 0;
    }

public:
    float id1779256003362; //风速
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779256003362 = (float)byteswap_float((float)id1779256003362, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779256003362;
        pos += sizeof(float);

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
        id1779256003362 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Request: dqyclzycsBase {
public:
    Request(void) {
        id1779255392346 = 0;
        id1779255394290 = 0;
        id1779255394442 = 0;
        id1779255394578 = 0;
        id1779255394731 = 0;
        id1779255394866 = 0;
        id1779255395010 = 0;
        id1779255396154 = 0;
        id1779255505395 = 0;
        id1779255505538 = 0;
        id1779255505698 = 0;
        id1779255505842 = 0;
        id1779255505994 = 0;
        id1779255506130 = 0;
        id1779255506283 = 0;
        id1779255510570 = 0;
        id1779255510722 = 0;
        id1779255510874 = 0;
        id1779255511018 = 0;
        id1779255511138 = 0;
    }

public:
    uint64_t id1779255392346; //时间戳
    float id1779255394290; //方位角
    float id1779255394442; //仰角
    float id1779255394578; //透过率（1049-1080nm）
    float id1779255394731; //透过率（1030nm）
    float id1779255394866; //透过率（589nm）
    float id1779255395010; //相干长度
    std::vector<Id1779255395154> id1779255395154; //气溶胶消光廓线-高度数组
    std::vector<Id1779255395298> id1779255395298; //气溶胶消光廓线-消光系数数组
    std::vector<Id1779255395442> id1779255395442; //风廓线-高度数组
    std::vector<Id1779255395586> id1779255395586; //风廓线-风向数组
    std::vector<Id1779255395730> id1779255395730; //风廓线-风速数组
    std::vector<Id1779255395866> id1779255395866; //风廓线-风向数组
    std::vector<Id1779255396010> id1779255396010; //风廓线-风速数组
    float id1779255396154; //地面温度
    float id1779255505395; //地面湿度
    float id1779255505538; //地面气压
    float id1779255505698; //地面风速
    float id1779255505842; //地面风向
    float id1779255505994; //地面湍流
    float id1779255506130; //地面能见度
    uint8_t id1779255506283; //倒伏状态
    uint8_t id1779255510570; //自检状态
    uint8_t id1779255510722; //预留
    uint8_t id1779255510874; //预留
    float id1779255511018; //预留
    float id1779255511138; //预留
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779255392346 = (uint64_t)byteswap64((uint64_t)id1779255392346, big_endian);
        id1779255394290 = (float)byteswap_float((float)id1779255394290, big_endian);
        id1779255394442 = (float)byteswap_float((float)id1779255394442, big_endian);
        id1779255394578 = (float)byteswap_float((float)id1779255394578, big_endian);
        id1779255394731 = (float)byteswap_float((float)id1779255394731, big_endian);
        id1779255394866 = (float)byteswap_float((float)id1779255394866, big_endian);
        id1779255395010 = (float)byteswap_float((float)id1779255395010, big_endian);
        id1779255396154 = (float)byteswap_float((float)id1779255396154, big_endian);
        id1779255505395 = (float)byteswap_float((float)id1779255505395, big_endian);
        id1779255505538 = (float)byteswap_float((float)id1779255505538, big_endian);
        id1779255505698 = (float)byteswap_float((float)id1779255505698, big_endian);
        id1779255505842 = (float)byteswap_float((float)id1779255505842, big_endian);
        id1779255505994 = (float)byteswap_float((float)id1779255505994, big_endian);
        id1779255506130 = (float)byteswap_float((float)id1779255506130, big_endian);
        id1779255506283 = (uint8_t)byteswap32((uint32_t)id1779255506283, big_endian);
        id1779255510570 = (uint8_t)byteswap32((uint32_t)id1779255510570, big_endian);
        id1779255510722 = (uint8_t)byteswap32((uint32_t)id1779255510722, big_endian);
        id1779255510874 = (uint8_t)byteswap32((uint32_t)id1779255510874, big_endian);
        id1779255511018 = (float)byteswap_float((float)id1779255511018, big_endian);
        id1779255511138 = (float)byteswap_float((float)id1779255511138, big_endian);
        for (size_t i = 0; i < id1779255395154.size(); i++) {id1779255395154[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779255395298.size(); i++) {id1779255395298[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779255395442.size(); i++) {id1779255395442[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779255395586.size(); i++) {id1779255395586[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779255395730.size(); i++) {id1779255395730[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779255395866.size(); i++) {id1779255395866[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779255396010.size(); i++) {id1779255396010[i].set_endian(big_endian);}
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(uint64_t)));
        *(uint64_t*)&buffer[pos] = id1779255392346;
        pos += sizeof(uint64_t);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779255394290;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779255394442;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779255394578;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779255394731;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779255394866;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779255395010;
        pos += sizeof(float);

        // 数组序列化
        for (size_t i = 0; i < id1779255395154.size(); i++) {
            std::vector<char> temp = id1779255395154[i].serialize();
            buffer.resize(buffer.size() + temp.size());
            memcpy(&buffer[pos], temp.data(), temp.size());
            pos += temp.size();
        }

        // 数组序列化
        for (size_t i = 0; i < id1779255395298.size(); i++) {
            std::vector<char> temp = id1779255395298[i].serialize();
            buffer.resize(buffer.size() + temp.size());
            memcpy(&buffer[pos], temp.data(), temp.size());
            pos += temp.size();
        }

        // 数组序列化
        for (size_t i = 0; i < id1779255395442.size(); i++) {
            std::vector<char> temp = id1779255395442[i].serialize();
            buffer.resize(buffer.size() + temp.size());
            memcpy(&buffer[pos], temp.data(), temp.size());
            pos += temp.size();
        }

        // 数组序列化
        for (size_t i = 0; i < id1779255395586.size(); i++) {
            std::vector<char> temp = id1779255395586[i].serialize();
            buffer.resize(buffer.size() + temp.size());
            memcpy(&buffer[pos], temp.data(), temp.size());
            pos += temp.size();
        }

        // 数组序列化
        for (size_t i = 0; i < id1779255395730.size(); i++) {
            std::vector<char> temp = id1779255395730[i].serialize();
            buffer.resize(buffer.size() + temp.size());
            memcpy(&buffer[pos], temp.data(), temp.size());
            pos += temp.size();
        }

        // 数组序列化
        for (size_t i = 0; i < id1779255395866.size(); i++) {
            std::vector<char> temp = id1779255395866[i].serialize();
            buffer.resize(buffer.size() + temp.size());
            memcpy(&buffer[pos], temp.data(), temp.size());
            pos += temp.size();
        }

        // 数组序列化
        for (size_t i = 0; i < id1779255396010.size(); i++) {
            std::vector<char> temp = id1779255396010[i].serialize();
            buffer.resize(buffer.size() + temp.size());
            memcpy(&buffer[pos], temp.data(), temp.size());
            pos += temp.size();
        }

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779255396154;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779255505395;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779255505538;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779255505698;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779255505842;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779255505994;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779255506130;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779255506283;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779255510570;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779255510722;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779255510874;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779255511018;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779255511138;
        pos += sizeof(float);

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
        id1779255392346 = *(uint64_t*)&buffer[pos];
        pos += sizeof(uint64_t);

        id1779255394290 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779255394442 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779255394578 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779255394731 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779255394866 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779255395010 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 初始化数组大小
        id1779255395154.resize(30);

        // 数组反序列化
        for (size_t i = 0; i < id1779255395154.size(); i++) {
            pos += id1779255395154[i].deserialize(&buffer[pos], size - pos);
        }

        // 初始化数组大小
        id1779255395298.resize(30);

        // 数组反序列化
        for (size_t i = 0; i < id1779255395298.size(); i++) {
            pos += id1779255395298[i].deserialize(&buffer[pos], size - pos);
        }

        // 初始化数组大小
        id1779255395442.resize(30);

        // 数组反序列化
        for (size_t i = 0; i < id1779255395442.size(); i++) {
            pos += id1779255395442[i].deserialize(&buffer[pos], size - pos);
        }

        // 初始化数组大小
        id1779255395586.resize(30);

        // 数组反序列化
        for (size_t i = 0; i < id1779255395586.size(); i++) {
            pos += id1779255395586[i].deserialize(&buffer[pos], size - pos);
        }

        // 初始化数组大小
        id1779255395730.resize(30);

        // 数组反序列化
        for (size_t i = 0; i < id1779255395730.size(); i++) {
            pos += id1779255395730[i].deserialize(&buffer[pos], size - pos);
        }

        // 初始化数组大小
        id1779255395866.resize(30);

        // 数组反序列化
        for (size_t i = 0; i < id1779255395866.size(); i++) {
            pos += id1779255395866[i].deserialize(&buffer[pos], size - pos);
        }

        // 初始化数组大小
        id1779255396010.resize(30);

        // 数组反序列化
        for (size_t i = 0; i < id1779255396010.size(); i++) {
            pos += id1779255396010[i].deserialize(&buffer[pos], size - pos);
        }

        id1779255396154 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779255505395 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779255505538 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779255505698 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779255505842 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779255505994 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779255506130 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779255506283 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779255510570 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779255510722 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779255510874 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779255511018 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779255511138 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Response: dqyclzycsBase {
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

class Result: dqyclzycsBase {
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
class dqyclzycs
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
    dqyclzycs set_endian(bool big_endian);

    /// @brief 序列化对象
    /// @param command_type 数据类型
    /// @return 序列化缓冲区
    std::vector<char> serialize(dqyclzycsCommandType command_type, bool big_endian);

    /// @brief 反序列化对象
    /// @param command_type 数据类型
    /// @param big_endian 是否为大端模式
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    void deserialize(dqyclzycsCommandType command_type, bool big_endian, const char* buffer, size_t size);

    /// @brief 打包
    /// @param command_type 数据类型
    /// @param head 头部，返回时会设置head中的datalen字段
    /// @param tail 尾部
    /// @param big_endian 是否为大端模式
    /// @return 打包后的数据缓冲区
    virtual std::vector<char> command_pack(dqyclzycsCommandType command_type, Head& head, Tail& tail, bool big_endian);

    /// @brief 解包
    /// @param command_type 数据类型
    /// @param head 头部
    /// @param tail 尾部
    /// @param buffer 输入缓冲区
    /// @param size 输入缓冲区大小
    /// @param big_endian 是否为大端模式
    /// @return 是否解包成功
    virtual bool command_unpack(dqyclzycsCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};

// 发送者
class dqyclzycsSender: public dqyclzycs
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
    std::vector<char> pack(dqyclzycsCommandType command_type, Head& head, Tail& tail, bool big_endian);

    /// @brief 解包
    /// @param command_type 数据类型
    /// @param head 头部
    /// @param tail 尾部
    /// @param buffer 输入缓冲区
    /// @param size 输入缓冲区大小
    /// @param big_endian 是否为大端模式
    /// @return 是否解包成功
    bool unpack(dqyclzycsCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};

// 接收者
class dqyclzycsRecvier: public dqyclzycs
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
    std::vector<char> pack(dqyclzycsCommandType command_type, Head& head, Tail& tail, bool big_endian);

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
    bool unpack(dqyclzycsCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};
}

//恢复字节对齐方式
#pragma pack(pop)

#endif
    