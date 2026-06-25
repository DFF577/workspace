
#ifndef GYZYCSSJB_H
#define GYZYCSSJB_H

#include <cstring>
#include <string>
#include <vector>

//设置1字节对齐
#pragma pack(push, 1)

//命名空间
namespace libgyzycssjb {

// 检查是不是大端模式
bool is_endian_big(void);

// 枚举
enum gyzycssjbCommandType {CommandRequest=0,CommandResponse=1,CommandResult=2};

// 基类
class gyzycssjbBase {
public:
    gyzycssjbBase(void) {}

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

class Head: gyzycssjbBase {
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

class Tail: gyzycssjbBase {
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

class Id1779258562212: gyzycssjbBase {
public:
    Id1779258562212(void) {
        id1779258961916 = 0;
    }

public:
    uint8_t id1779258961916; //照明JGCG状态
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779258961916 = (uint8_t)byteswap32((uint32_t)id1779258961916, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779258961916;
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
        id1779258961916 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        // 返回结果
        return pos;
    }
};

class Id1779258562371: gyzycssjbBase {
public:
    Id1779258562371(void) {
        id1779258962668 = 0;
    }

public:
    uint8_t id1779258962668; //指示光状态
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779258962668 = (uint8_t)byteswap32((uint32_t)id1779258962668, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779258962668;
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
        id1779258962668 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        // 返回结果
        return pos;
    }
};

class Id1779258562531: gyzycssjbBase {
public:
    Id1779258562531(void) {
        id1779258963581 = 0;
        id1779259705948 = 0;
        id1779259706740 = 0;
        id1779259711261 = 0;
        id1779259711836 = 0;
        id1779259712004 = 0;
        id1779259712172 = 0;
        id1779259712332 = 0;
        id1779259712500 = 0;
        id1779259712668 = 0;
        id1779259712828 = 0;
        id1779259712988 = 0;
        id1779259713164 = 0;
        id1779259713348 = 0;
        id1779259714605 = 0;
        id1779259714780 = 0;
    }

public:
    uint16_t id1779258963581:1; //1路
    uint16_t id1779259705948:1; //2路
    uint16_t id1779259706740:1; //3路
    uint16_t id1779259711261:1; //4路
    uint16_t id1779259711836:1; //5路
    uint16_t id1779259712004:1; //6路
    uint16_t id1779259712172:1; //7路
    uint16_t id1779259712332:1; //8路
    uint16_t id1779259712500:1; //9路
    uint16_t id1779259712668:1; //10路
    uint16_t id1779259712828:1; //11路
    uint16_t id1779259712988:1; //12路
    uint16_t id1779259713164:1; //13路
    uint16_t id1779259713348:1; //14路
    uint16_t id1779259714605:1; //15路
    uint16_t id1779259714780:1; //16路
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779258963581 = (uint16_t)byteswap16((uint16_t)id1779258963581, big_endian);
        id1779259705948 = (uint16_t)byteswap16((uint16_t)id1779259705948, big_endian);
        id1779259706740 = (uint16_t)byteswap16((uint16_t)id1779259706740, big_endian);
        id1779259711261 = (uint16_t)byteswap16((uint16_t)id1779259711261, big_endian);
        id1779259711836 = (uint16_t)byteswap16((uint16_t)id1779259711836, big_endian);
        id1779259712004 = (uint16_t)byteswap16((uint16_t)id1779259712004, big_endian);
        id1779259712172 = (uint16_t)byteswap16((uint16_t)id1779259712172, big_endian);
        id1779259712332 = (uint16_t)byteswap16((uint16_t)id1779259712332, big_endian);
        id1779259712500 = (uint16_t)byteswap16((uint16_t)id1779259712500, big_endian);
        id1779259712668 = (uint16_t)byteswap16((uint16_t)id1779259712668, big_endian);
        id1779259712828 = (uint16_t)byteswap16((uint16_t)id1779259712828, big_endian);
        id1779259712988 = (uint16_t)byteswap16((uint16_t)id1779259712988, big_endian);
        id1779259713164 = (uint16_t)byteswap16((uint16_t)id1779259713164, big_endian);
        id1779259713348 = (uint16_t)byteswap16((uint16_t)id1779259713348, big_endian);
        id1779259714605 = (uint16_t)byteswap16((uint16_t)id1779259714605, big_endian);
        id1779259714780 = (uint16_t)byteswap16((uint16_t)id1779259714780, big_endian);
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

class Id1779258563275: gyzycssjbBase {
public:
    Id1779258563275(void) {
        id1779260174564 = 0;
        id1779260174932 = 0;
    }

public:
    uint16_t id1779260174564:8; //预留1
    uint16_t id1779260174932:8; //预留2
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779260174564 = (uint16_t)byteswap16((uint16_t)id1779260174564, big_endian);
        id1779260174932 = (uint16_t)byteswap16((uint16_t)id1779260174932, big_endian);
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

class Id1779260241941: gyzycssjbBase {
public:
    Id1779260241941(void) {
        id1779415831650 = 0;
    }

public:
    float id1779415831650; //温度
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779415831650 = (float)byteswap_float((float)id1779415831650, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779415831650;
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
        id1779415831650 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779260348901: gyzycssjbBase {
public:
    Id1779260348901(void) {
        id1779416235324 = 0;
    }

public:
    float id1779416235324; //湿度
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779416235324 = (float)byteswap_float((float)id1779416235324, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779416235324;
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
        id1779416235324 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779260348500: gyzycssjbBase {
public:
    Id1779260348500(void) {
        id1779416236370 = 0;
    }

public:
    float id1779416236370; //voc
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779416236370 = (float)byteswap_float((float)id1779416236370, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779416236370;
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
        id1779416236370 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779260643222: gyzycssjbBase {
public:
    Id1779260643222(void) {
        id1779416238106 = 0;
    }

public:
    uint32_t id1779416238106; //洁净度
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779416238106 = (uint32_t)byteswap32((uint32_t)id1779416238106, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(uint32_t)));
        *(uint32_t*)&buffer[pos] = id1779416238106;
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
        id1779416238106 = *(uint32_t*)&buffer[pos];
        pos += sizeof(uint32_t);

        // 返回结果
        return pos;
    }
};

class Id1779260662909: gyzycssjbBase {
public:
    Id1779260662909(void) {
        id1779416240186 = 0;
    }

public:
    float id1779416240186; //压力
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779416240186 = (float)byteswap_float((float)id1779416240186, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779416240186;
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
        id1779416240186 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779258563419: gyzycssjbBase {
public:
    Id1779258563419(void) {}

public:
    std::vector<Id1779260241941> id1779260241941; //温度数组
    std::vector<Id1779260348901> id1779260348901; //湿度数组
    std::vector<Id1779260348500> id1779260348500; //voc数组
    std::vector<Id1779260643222> id1779260643222; //洁净度数组
    std::vector<Id1779260662909> id1779260662909; //压力数组
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        for (size_t i = 0; i < id1779260241941.size(); i++) {id1779260241941[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779260348901.size(); i++) {id1779260348901[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779260348500.size(); i++) {id1779260348500[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779260643222.size(); i++) {id1779260643222[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779260662909.size(); i++) {id1779260662909[i].set_endian(big_endian);}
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

class Id1779260759197: gyzycssjbBase {
public:
    Id1779260759197(void) {
        id1779416451315 = 0;
    }

public:
    float id1779416451315; //光轴位置
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779416451315 = (float)byteswap_float((float)id1779416451315, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779416451315;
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
        id1779416451315 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779260759525: gyzycssjbBase {
public:
    Id1779260759525(void) {
        id1779416462235 = 0;
    }

public:
    float id1779416462235; //功率
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779416462235 = (float)byteswap_float((float)id1779416462235, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779416462235;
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
        id1779416462235 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779260763661: gyzycssjbBase {
public:
    Id1779260763661(void) {
        id1779416476482 = 0;
    }

public:
    float id1779416476482; //晶体端面温度1
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779416476482 = (float)byteswap_float((float)id1779416476482, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779416476482;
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
        id1779416476482 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779260763894: gyzycssjbBase {
public:
    Id1779260763894(void) {
        id1779416486779 = 0;
    }

public:
    float id1779416486779; //晶体端面温度2
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779416486779 = (float)byteswap_float((float)id1779416486779, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779416486779;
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
        id1779416486779 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779260765589: gyzycssjbBase {
public:
    Id1779260765589(void) {
        id1779416503083 = 0;
    }

public:
    float id1779416503083; //psd_x值
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779416503083 = (float)byteswap_float((float)id1779416503083, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779416503083;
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
        id1779416503083 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779260846327: gyzycssjbBase {
public:
    Id1779260846327(void) {
        id1779416512587 = 0;
    }

public:
    float id1779416512587; //psd_y值
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779416512587 = (float)byteswap_float((float)id1779416512587, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779416512587;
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
        id1779416512587 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779258636916: gyzycssjbBase {
public:
    Id1779258636916(void) {}

public:
    std::vector<Id1779260759197> id1779260759197; //光轴位置数组
    std::vector<Id1779260759525> id1779260759525; //功率数组
    std::vector<Id1779260763661> id1779260763661; //晶体端面温度1数组
    std::vector<Id1779260763894> id1779260763894; //晶体端面温度2数组
    std::vector<Id1779260765589> id1779260765589; //psd_x值数组
    std::vector<Id1779260846327> id1779260846327; //psd_y值数组
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        for (size_t i = 0; i < id1779260759197.size(); i++) {id1779260759197[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779260759525.size(); i++) {id1779260759525[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779260763661.size(); i++) {id1779260763661[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779260763894.size(); i++) {id1779260763894[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779260765589.size(); i++) {id1779260765589[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779260846327.size(); i++) {id1779260846327[i].set_endian(big_endian);}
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

class Request: gyzycssjbBase {
public:
    Request(void) {
        id1779258560988 = 0;
        id1779258562675 = 0;
        id1779258562827 = 0;
        id1779258562979 = 0;
        id1779258563147 = 0;
    }

public:
    uint64_t id1779258560988; //时间戳
    std::vector<Id1779258562212> id1779258562212; //照明JGCG状态数组
    std::vector<Id1779258562371> id1779258562371; //指示光状态数组
    Id1779258562531 id1779258562531;
    uint8_t id1779258562675; //GY是否刹车
    uint8_t id1779258562827; //整体出光状态
    uint8_t id1779258562979; //整体出光具备状态
    uint8_t id1779258563147; //触发方式
    Id1779258563275 id1779258563275;
    std::vector<Id1779258563419> id1779258563419; //（JG器1-16）环境参数数组
    std::vector<Id1779258636916> id1779258636916; //出光监测参数数组
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779258560988 = (uint64_t)byteswap64((uint64_t)id1779258560988, big_endian);
        id1779258562675 = (uint8_t)byteswap32((uint32_t)id1779258562675, big_endian);
        id1779258562827 = (uint8_t)byteswap32((uint32_t)id1779258562827, big_endian);
        id1779258562979 = (uint8_t)byteswap32((uint32_t)id1779258562979, big_endian);
        id1779258563147 = (uint8_t)byteswap32((uint32_t)id1779258563147, big_endian);
        for (size_t i = 0; i < id1779258562212.size(); i++) {id1779258562212[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779258562371.size(); i++) {id1779258562371[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779258563419.size(); i++) {id1779258563419[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779258636916.size(); i++) {id1779258636916[i].set_endian(big_endian);}
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(uint64_t)));
        *(uint64_t*)&buffer[pos] = id1779258560988;
        pos += sizeof(uint64_t);

        // 数组序列化
        for (size_t i = 0; i < id1779258562212.size(); i++) {
            std::vector<char> temp = id1779258562212[i].serialize();
            buffer.resize(buffer.size() + temp.size());
            memcpy(&buffer[pos], temp.data(), temp.size());
            pos += temp.size();
        }

        // 数组序列化
        for (size_t i = 0; i < id1779258562371.size(); i++) {
            std::vector<char> temp = id1779258562371[i].serialize();
            buffer.resize(buffer.size() + temp.size());
            memcpy(&buffer[pos], temp.data(), temp.size());
            pos += temp.size();
        }

        // 结构体序列化
        std::vector<char> temp_id1779258562531 = id1779258562531.serialize();
        buffer.resize(buffer.size() + temp_id1779258562531.size());
        memcpy(&buffer[pos], temp_id1779258562531.data(), temp_id1779258562531.size());
        pos += temp_id1779258562531.size();

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779258562675;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779258562827;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779258562979;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779258563147;
        pos += sizeof(uint8_t);

        // 结构体序列化
        std::vector<char> temp_id1779258563275 = id1779258563275.serialize();
        buffer.resize(buffer.size() + temp_id1779258563275.size());
        memcpy(&buffer[pos], temp_id1779258563275.data(), temp_id1779258563275.size());
        pos += temp_id1779258563275.size();

        // 数组序列化
        for (size_t i = 0; i < id1779258563419.size(); i++) {
            std::vector<char> temp = id1779258563419[i].serialize();
            buffer.resize(buffer.size() + temp.size());
            memcpy(&buffer[pos], temp.data(), temp.size());
            pos += temp.size();
        }

        // 数组序列化
        for (size_t i = 0; i < id1779258636916.size(); i++) {
            std::vector<char> temp = id1779258636916[i].serialize();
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
        id1779258560988 = *(uint64_t*)&buffer[pos];
        pos += sizeof(uint64_t);

        // 初始化数组大小
        id1779258562212.resize(16);

        // 数组反序列化
        for (size_t i = 0; i < id1779258562212.size(); i++) {
            pos += id1779258562212[i].deserialize(&buffer[pos], size - pos);
        }

        // 初始化数组大小
        id1779258562371.resize(16);

        // 数组反序列化
        for (size_t i = 0; i < id1779258562371.size(); i++) {
            pos += id1779258562371[i].deserialize(&buffer[pos], size - pos);
        }

        // 结构体反序列化
        pos += id1779258562531.deserialize(&buffer[pos], size - pos);

        id1779258562675 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779258562827 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779258562979 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779258563147 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        // 结构体反序列化
        pos += id1779258563275.deserialize(&buffer[pos], size - pos);

        // 初始化数组大小
        id1779258563419.resize(1);

        // 数组反序列化
        for (size_t i = 0; i < id1779258563419.size(); i++) {
            pos += id1779258563419[i].deserialize(&buffer[pos], size - pos);
        }

        // 初始化数组大小
        id1779258636916.resize(1);

        // 数组反序列化
        for (size_t i = 0; i < id1779258636916.size(); i++) {
            pos += id1779258636916[i].deserialize(&buffer[pos], size - pos);
        }

        // 返回结果
        return pos;
    }
};

class Response: gyzycssjbBase {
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

class Result: gyzycssjbBase {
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
class gyzycssjb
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
    gyzycssjb set_endian(bool big_endian);

    /// @brief 序列化对象
    /// @param command_type 数据类型
    /// @return 序列化缓冲区
    std::vector<char> serialize(gyzycssjbCommandType command_type, bool big_endian);

    /// @brief 反序列化对象
    /// @param command_type 数据类型
    /// @param big_endian 是否为大端模式
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    void deserialize(gyzycssjbCommandType command_type, bool big_endian, const char* buffer, size_t size);

    /// @brief 打包
    /// @param command_type 数据类型
    /// @param head 头部，返回时会设置head中的datalen字段
    /// @param tail 尾部
    /// @param big_endian 是否为大端模式
    /// @return 打包后的数据缓冲区
    virtual std::vector<char> command_pack(gyzycssjbCommandType command_type, Head& head, Tail& tail, bool big_endian);

    /// @brief 解包
    /// @param command_type 数据类型
    /// @param head 头部
    /// @param tail 尾部
    /// @param buffer 输入缓冲区
    /// @param size 输入缓冲区大小
    /// @param big_endian 是否为大端模式
    /// @return 是否解包成功
    virtual bool command_unpack(gyzycssjbCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};

// 发送者
class gyzycssjbSender: public gyzycssjb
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
    std::vector<char> pack(gyzycssjbCommandType command_type, Head& head, Tail& tail, bool big_endian);

    /// @brief 解包
    /// @param command_type 数据类型
    /// @param head 头部
    /// @param tail 尾部
    /// @param buffer 输入缓冲区
    /// @param size 输入缓冲区大小
    /// @param big_endian 是否为大端模式
    /// @return 是否解包成功
    bool unpack(gyzycssjbCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};

// 接收者
class gyzycssjbRecvier: public gyzycssjb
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
    std::vector<char> pack(gyzycssjbCommandType command_type, Head& head, Tail& tail, bool big_endian);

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
    bool unpack(gyzycssjbCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};
}

//恢复字节对齐方式
#pragma pack(pop)

#endif
    