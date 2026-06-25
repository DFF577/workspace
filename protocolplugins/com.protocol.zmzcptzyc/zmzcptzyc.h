
#ifndef ZMZCPTZYC_H
#define ZMZCPTZYC_H

#include <cstring>
#include <string>
#include <vector>

//设置1字节对齐
#pragma pack(push, 1)

//命名空间
namespace libzmzcptzyc {

// 检查是不是大端模式
bool is_endian_big(void);

// 枚举
enum zmzcptzycCommandType {CommandRequest=0,CommandResponse=1,CommandResult=2};

// 基类
class zmzcptzycBase {
public:
    zmzcptzycBase(void) {}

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

class Head: zmzcptzycBase {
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

class Tail: zmzcptzycBase {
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

class Id1779257498251: zmzcptzycBase {
public:
    Id1779257498251(void) {
        id1779257841683 = 0;
        id1779257841861 = 0;
        id1779257842067 = 0;
        id1779257842475 = 0;
        id1779257842707 = 0;
        id1779257843051 = 0;
        id1779257843339 = 0;
        id1779257843867 = 0;
    }

public:
    uint64_t id1779257841683:8; //舱1温度状态
    uint64_t id1779257841861:8; //舱2温度状态
    uint64_t id1779257842067:8; //舱1湿度
    uint64_t id1779257842475:8; //舱2湿度
    uint64_t id1779257842707:8; //舱3温度状态
    uint64_t id1779257843051:8; //舱4温度状态
    uint64_t id1779257843339:8; //环控开关状态
    uint64_t id1779257843867:8; //环控到位状态
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779257841683 = (uint64_t)byteswap64((uint64_t)id1779257841683, big_endian);
        id1779257841861 = (uint64_t)byteswap64((uint64_t)id1779257841861, big_endian);
        id1779257842067 = (uint64_t)byteswap64((uint64_t)id1779257842067, big_endian);
        id1779257842475 = (uint64_t)byteswap64((uint64_t)id1779257842475, big_endian);
        id1779257842707 = (uint64_t)byteswap64((uint64_t)id1779257842707, big_endian);
        id1779257843051 = (uint64_t)byteswap64((uint64_t)id1779257843051, big_endian);
        id1779257843339 = (uint64_t)byteswap64((uint64_t)id1779257843339, big_endian);
        id1779257843867 = (uint64_t)byteswap64((uint64_t)id1779257843867, big_endian);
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

class Id1779257498411: zmzcptzycBase {
public:
    Id1779257498411(void) {
        id1779258009203 = 0;
        id1779258009412 = 0;
    }

public:
    uint32_t id1779258009203:16; //1PU1燃油量
    uint32_t id1779258009412:16; //1PU2燃油量
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779258009203 = (uint32_t)byteswap32((uint32_t)id1779258009203, big_endian);
        id1779258009412 = (uint32_t)byteswap32((uint32_t)id1779258009412, big_endian);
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

class Request: zmzcptzycBase {
public:
    Request(void) {
        id1779257495459 = 0;
        id1779257495619 = 0;
        id1779257495763 = 0;
        id1779257495923 = 0;
        id1779257496067 = 0;
        id1779257496228 = 0;
        id1779257496371 = 0;
        id1779257496523 = 0;
        id1779257496675 = 0;
        id1779257496819 = 0;
        id1779257496979 = 0;
        id1779257497139 = 0;
        id1779257497283 = 0;
        id1779257497443 = 0;
        id1779257497635 = 0;
        id1779257497763 = 0;
        id1779257497931 = 0;
        id1779257498083 = 0;
        id1779257498579 = 0;
        id1779257498739 = 0;
        id1779257498923 = 0;
    }

public:
    uint64_t id1779257495459; //时间戳
    uint8_t id1779257495619; //主动减振设备状态
    uint8_t id1779257495763; //AXP舱盖状态
    uint8_t id1779257495923; //大气舱盖状态
    uint8_t id1779257496067; //气象舱盖状态
    uint8_t id1779257496228; //悬架调平/恢复状态
    uint8_t id1779257496371; //平台解锁/加固状态
    uint8_t id1779257496523; //支腿展开/撤收状态
    uint8_t id1779257496675; //电池包状态
    float id1779257496819; //舱1温度
    float id1779257496979; //舱1湿度
    float id1779257497139; //舱2温度1
    float id1779257497283; //舱2温度2
    float id1779257497443; //舱2温度3
    float id1779257497635; //舱2温度4
    float id1779257497763; //舱2湿度
    float id1779257497931; //舱3温度
    float id1779257498083; //舱4温度
    Id1779257498251 id1779257498251;
    Id1779257498411 id1779257498411;
    uint16_t id1779257498579; //底盘电池电量SOC
    uint8_t id1779257498739; //主动减振设备状态
    uint8_t id1779257498923; //环控总故障
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779257495459 = (uint64_t)byteswap64((uint64_t)id1779257495459, big_endian);
        id1779257495619 = (uint8_t)byteswap32((uint32_t)id1779257495619, big_endian);
        id1779257495763 = (uint8_t)byteswap32((uint32_t)id1779257495763, big_endian);
        id1779257495923 = (uint8_t)byteswap32((uint32_t)id1779257495923, big_endian);
        id1779257496067 = (uint8_t)byteswap32((uint32_t)id1779257496067, big_endian);
        id1779257496228 = (uint8_t)byteswap32((uint32_t)id1779257496228, big_endian);
        id1779257496371 = (uint8_t)byteswap32((uint32_t)id1779257496371, big_endian);
        id1779257496523 = (uint8_t)byteswap32((uint32_t)id1779257496523, big_endian);
        id1779257496675 = (uint8_t)byteswap32((uint32_t)id1779257496675, big_endian);
        id1779257496819 = (float)byteswap_float((float)id1779257496819, big_endian);
        id1779257496979 = (float)byteswap_float((float)id1779257496979, big_endian);
        id1779257497139 = (float)byteswap_float((float)id1779257497139, big_endian);
        id1779257497283 = (float)byteswap_float((float)id1779257497283, big_endian);
        id1779257497443 = (float)byteswap_float((float)id1779257497443, big_endian);
        id1779257497635 = (float)byteswap_float((float)id1779257497635, big_endian);
        id1779257497763 = (float)byteswap_float((float)id1779257497763, big_endian);
        id1779257497931 = (float)byteswap_float((float)id1779257497931, big_endian);
        id1779257498083 = (float)byteswap_float((float)id1779257498083, big_endian);
        id1779257498579 = (uint16_t)byteswap16((uint16_t)id1779257498579, big_endian);
        id1779257498739 = (uint8_t)byteswap32((uint32_t)id1779257498739, big_endian);
        id1779257498923 = (uint8_t)byteswap32((uint32_t)id1779257498923, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(uint64_t)));
        *(uint64_t*)&buffer[pos] = id1779257495459;
        pos += sizeof(uint64_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779257495619;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779257495763;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779257495923;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779257496067;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779257496228;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779257496371;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779257496523;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779257496675;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779257496819;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779257496979;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779257497139;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779257497283;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779257497443;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779257497635;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779257497763;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779257497931;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779257498083;
        pos += sizeof(float);

        // 结构体序列化
        std::vector<char> temp_id1779257498251 = id1779257498251.serialize();
        buffer.resize(buffer.size() + temp_id1779257498251.size());
        memcpy(&buffer[pos], temp_id1779257498251.data(), temp_id1779257498251.size());
        pos += temp_id1779257498251.size();

        // 结构体序列化
        std::vector<char> temp_id1779257498411 = id1779257498411.serialize();
        buffer.resize(buffer.size() + temp_id1779257498411.size());
        memcpy(&buffer[pos], temp_id1779257498411.data(), temp_id1779257498411.size());
        pos += temp_id1779257498411.size();

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779257498579;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779257498739;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779257498923;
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
        id1779257495459 = *(uint64_t*)&buffer[pos];
        pos += sizeof(uint64_t);

        id1779257495619 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779257495763 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779257495923 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779257496067 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779257496228 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779257496371 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779257496523 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779257496675 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779257496819 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779257496979 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779257497139 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779257497283 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779257497443 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779257497635 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779257497763 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779257497931 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779257498083 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 结构体反序列化
        pos += id1779257498251.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779257498411.deserialize(&buffer[pos], size - pos);

        id1779257498579 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779257498739 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779257498923 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        // 返回结果
        return pos;
    }
};

class Response: zmzcptzycBase {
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

class Result: zmzcptzycBase {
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
class zmzcptzyc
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
    zmzcptzyc set_endian(bool big_endian);

    /// @brief 序列化对象
    /// @param command_type 数据类型
    /// @return 序列化缓冲区
    std::vector<char> serialize(zmzcptzycCommandType command_type, bool big_endian);

    /// @brief 反序列化对象
    /// @param command_type 数据类型
    /// @param big_endian 是否为大端模式
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    void deserialize(zmzcptzycCommandType command_type, bool big_endian, const char* buffer, size_t size);

    /// @brief 打包
    /// @param command_type 数据类型
    /// @param head 头部，返回时会设置head中的datalen字段
    /// @param tail 尾部
    /// @param big_endian 是否为大端模式
    /// @return 打包后的数据缓冲区
    virtual std::vector<char> command_pack(zmzcptzycCommandType command_type, Head& head, Tail& tail, bool big_endian);

    /// @brief 解包
    /// @param command_type 数据类型
    /// @param head 头部
    /// @param tail 尾部
    /// @param buffer 输入缓冲区
    /// @param size 输入缓冲区大小
    /// @param big_endian 是否为大端模式
    /// @return 是否解包成功
    virtual bool command_unpack(zmzcptzycCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};

// 发送者
class zmzcptzycSender: public zmzcptzyc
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
    std::vector<char> pack(zmzcptzycCommandType command_type, Head& head, Tail& tail, bool big_endian);

    /// @brief 解包
    /// @param command_type 数据类型
    /// @param head 头部
    /// @param tail 尾部
    /// @param buffer 输入缓冲区
    /// @param size 输入缓冲区大小
    /// @param big_endian 是否为大端模式
    /// @return 是否解包成功
    bool unpack(zmzcptzycCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};

// 接收者
class zmzcptzycRecvier: public zmzcptzyc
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
    std::vector<char> pack(zmzcptzycCommandType command_type, Head& head, Tail& tail, bool big_endian);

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
    bool unpack(zmzcptzycCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};
}

//恢复字节对齐方式
#pragma pack(pop)

#endif
    