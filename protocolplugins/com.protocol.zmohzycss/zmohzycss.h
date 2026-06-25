
#ifndef ZMOHZYCSS_H
#define ZMOHZYCSS_H

#include <cstring>
#include <string>
#include <vector>

//设置1字节对齐
#pragma pack(push, 1)

//命名空间
namespace libzmohzycss {

// 检查是不是大端模式
bool is_endian_big(void);

// 枚举
enum zmohzycssCommandType {CommandRequest=0,CommandResponse=1,CommandResult=2};

// 基类
class zmohzycssBase {
public:
    zmohzycssBase(void) {}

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

class Head: zmohzycssBase {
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

class Tail: zmohzycssBase {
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

class Id1779246923917: zmohzycssBase {
public:
    Id1779246923917(void) {
        id1779246976333 = 0;
        id1779246976885 = 0;
    }

public:
    float id1779246976333; //照明光光轴X
    float id1779246976885; //照明光光轴Y
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779246976333 = (float)byteswap_float((float)id1779246976333, big_endian);
        id1779246976885 = (float)byteswap_float((float)id1779246976885, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779246976333;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779246976885;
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
        id1779246976333 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779246976885 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Id1779247407862: zmohzycssBase {
public:
    Id1779247407862(void) {
        id1779417032003 = 0;
        id1779417032539 = 0;
        id1779417032979 = 0;
        id1779417035491 = 0;
        id1779417037635 = 0;
        id1779417038283 = 0;
        id1779417040508 = 0;
        id1779417043092 = 0;
        id1779417043491 = 0;
        id1779417047603 = 0;
        id1779417091676 = 0;
        id1779417091979 = 0;
        id1779417092283 = 0;
        id1779417131277 = 0;
        id1779417131459 = 0;
        id1779417131699 = 0;
    }

public:
    int16_t id1779417032003:1; //2号激光器
    int16_t id1779417032539:1; //4号激光器
    int16_t id1779417032979:1; //6号激光器
    int16_t id1779417035491:1; //8号激光器
    int16_t id1779417037635:1; //10号激光器
    int16_t id1779417038283:1; //12号激光器
    int16_t id1779417040508:1; //14号激光器
    int16_t id1779417043092:1; //16号激光器
    int16_t id1779417043491:1; //1号激光器
    int16_t id1779417047603:1; //3号激光器
    int16_t id1779417091676:1; //5号激光器
    int16_t id1779417091979:1; //7号激光器
    int16_t id1779417092283:1; //9号激光器
    int16_t id1779417131277:1; //11号激光器
    int16_t id1779417131459:1; //13号激光器
    int16_t id1779417131699:1; //15号激光器
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779417032003 = (int16_t)byteswap16((uint16_t)id1779417032003, big_endian);
        id1779417032539 = (int16_t)byteswap16((uint16_t)id1779417032539, big_endian);
        id1779417032979 = (int16_t)byteswap16((uint16_t)id1779417032979, big_endian);
        id1779417035491 = (int16_t)byteswap16((uint16_t)id1779417035491, big_endian);
        id1779417037635 = (int16_t)byteswap16((uint16_t)id1779417037635, big_endian);
        id1779417038283 = (int16_t)byteswap16((uint16_t)id1779417038283, big_endian);
        id1779417040508 = (int16_t)byteswap16((uint16_t)id1779417040508, big_endian);
        id1779417043092 = (int16_t)byteswap16((uint16_t)id1779417043092, big_endian);
        id1779417043491 = (int16_t)byteswap16((uint16_t)id1779417043491, big_endian);
        id1779417047603 = (int16_t)byteswap16((uint16_t)id1779417047603, big_endian);
        id1779417091676 = (int16_t)byteswap16((uint16_t)id1779417091676, big_endian);
        id1779417091979 = (int16_t)byteswap16((uint16_t)id1779417091979, big_endian);
        id1779417092283 = (int16_t)byteswap16((uint16_t)id1779417092283, big_endian);
        id1779417131277 = (int16_t)byteswap16((uint16_t)id1779417131277, big_endian);
        id1779417131459 = (int16_t)byteswap16((uint16_t)id1779417131459, big_endian);
        id1779417131699 = (int16_t)byteswap16((uint16_t)id1779417131699, big_endian);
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

class Id1779247509008: zmohzycssBase {
public:
    Id1779247509008(void) {
        id1779247566263 = 0;
        id1779247629726 = 0;
    }

public:
    float id1779247566263; //照明光X向偏转角
    float id1779247629726; //照明光Y向偏转角
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779247566263 = (float)byteswap_float((float)id1779247566263, big_endian);
        id1779247629726 = (float)byteswap_float((float)id1779247629726, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247566263;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247629726;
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
        id1779247566263 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779247629726 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 返回结果
        return pos;
    }
};

class Request: zmohzycssBase {
public:
    Request(void) {
        id1779245056292 = 0;
        id1779245056988 = 0;
        id1779245057748 = 0;
        id1779245057916 = 0;
        id1779245058237 = 0;
        id1779245058404 = 0;
        id1779245058564 = 0;
        id1779245058716 = 0;
        id1779245260428 = 0;
        id1779245260580 = 0;
        id1779245260740 = 0;
        id1779245260892 = 0;
        id1779245261036 = 0;
        id1779245261204 = 0;
        id1779245261364 = 0;
        id1779245331852 = 0;
        id1779245332012 = 0;
        id1779245332164 = 0;
        id1779245332316 = 0;
        id1779247406781 = 0;
        id1779247407214 = 0;
        id1779247407365 = 0;
        id1779247407558 = 0;
        id1779247408237 = 0;
        id1779247408526 = 0;
        id1779247408965 = 0;
        id1779247409141 = 0;
        id1779247671399 = 0;
        id1779247671742 = 0;
        id1779247671910 = 0;
        id1779247674358 = 0;
        id1779247674526 = 0;
        id1779247674670 = 0;
        id1779247674821 = 0;
        id1779247674973 = 0;
        id1779247675134 = 0;
        id1779247675277 = 0;
        id1779247767358 = 0;
        id1779247767517 = 0;
        id1779247787998 = 0;
        id1779247788157 = 0;
    }

public:
    uint64_t id1779245056292; //时间戳
    uint16_t id1779245056988; //光稳状态
    uint16_t id1779245057748; //工作状态
    uint16_t id1779245057916; //导引GY状态
    uint16_t id1779245058237; //机上信标JG器状态
    float id1779245058404; //照明光功率值
    float id1779245058564; //照明光光束质量
    float id1779245058716; //共用舱压力
    uint32_t id1779245260428; //共用舱粒子数
    float id1779245260580; //共用舱温度
    float id1779245260740; //共用舱湿度
    float id1779245260892; //机上信标温度
    float id1779245261036; //机上信标湿度
    float id1779245261204; //机上信标光轴坐标X
    float id1779245261364; //机上信标光轴坐标Y
    float id1779245331852; //机上信标光瞳坐标X
    float id1779245332012; //机上信标光瞳坐标Y
    float id1779245332164; //合束远场光轴X
    float id1779245332316; //合束远场光轴Y
    std::vector<Id1779246923917> id1779246923917; //照明光数组
    uint32_t id1779247406781; //舱2（耦合/AO）内通道洁净度(暂时不用)
    int16_t id1779247407214; //舱2（耦合/AO）内通道压差(暂时不用)
    int16_t id1779247407365; //舱2（耦合/AO）内通道温度(暂时不用)
    int16_t id1779247407558; //舱2（耦合/AO）内通道湿度(暂时不用)
    Id1779247407862 id1779247407862;
    float id1779247408237; //气压1
    float id1779247408526; //气压2
    float id1779247408965; //气压3
    float id1779247409141; //气压4
    std::vector<Id1779247509008> id1779247509008; //照明光偏转角数组
    float id1779247671399; //偏振舱1-1热像仪温度
    float id1779247671742; //舱2-1热像仪温度
    float id1779247671910; //舱2-2热像仪温度
    float id1779247674358; //舱3-1热像仪温度
    float id1779247674526; //舱3-2热像仪温度
    float id1779247674670; //舱4-1热像仪温度
    float id1779247674821; //舱5-1热像仪温度
    float id1779247674973; //舱6-1热像仪温度
    float id1779247675134; //舱6-2热像仪温度
    float id1779247675277; //舱7-1热像仪温度
    float id1779247767358; //舱7-2热像仪温度
    float id1779247767517; //舱8-1热像仪温度
    uint32_t id1779247787998; //偏振舱温度异常数量
    uint32_t id1779247788157; //衰减切换档位状态
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779245056292 = (uint64_t)byteswap64((uint64_t)id1779245056292, big_endian);
        id1779245056988 = (uint16_t)byteswap16((uint16_t)id1779245056988, big_endian);
        id1779245057748 = (uint16_t)byteswap16((uint16_t)id1779245057748, big_endian);
        id1779245057916 = (uint16_t)byteswap16((uint16_t)id1779245057916, big_endian);
        id1779245058237 = (uint16_t)byteswap16((uint16_t)id1779245058237, big_endian);
        id1779245058404 = (float)byteswap_float((float)id1779245058404, big_endian);
        id1779245058564 = (float)byteswap_float((float)id1779245058564, big_endian);
        id1779245058716 = (float)byteswap_float((float)id1779245058716, big_endian);
        id1779245260428 = (uint32_t)byteswap32((uint32_t)id1779245260428, big_endian);
        id1779245260580 = (float)byteswap_float((float)id1779245260580, big_endian);
        id1779245260740 = (float)byteswap_float((float)id1779245260740, big_endian);
        id1779245260892 = (float)byteswap_float((float)id1779245260892, big_endian);
        id1779245261036 = (float)byteswap_float((float)id1779245261036, big_endian);
        id1779245261204 = (float)byteswap_float((float)id1779245261204, big_endian);
        id1779245261364 = (float)byteswap_float((float)id1779245261364, big_endian);
        id1779245331852 = (float)byteswap_float((float)id1779245331852, big_endian);
        id1779245332012 = (float)byteswap_float((float)id1779245332012, big_endian);
        id1779245332164 = (float)byteswap_float((float)id1779245332164, big_endian);
        id1779245332316 = (float)byteswap_float((float)id1779245332316, big_endian);
        id1779247406781 = (uint32_t)byteswap32((uint32_t)id1779247406781, big_endian);
        id1779247407214 = (int16_t)byteswap16((uint16_t)id1779247407214, big_endian);
        id1779247407365 = (int16_t)byteswap16((uint16_t)id1779247407365, big_endian);
        id1779247407558 = (int16_t)byteswap16((uint16_t)id1779247407558, big_endian);
        id1779247408237 = (float)byteswap_float((float)id1779247408237, big_endian);
        id1779247408526 = (float)byteswap_float((float)id1779247408526, big_endian);
        id1779247408965 = (float)byteswap_float((float)id1779247408965, big_endian);
        id1779247409141 = (float)byteswap_float((float)id1779247409141, big_endian);
        id1779247671399 = (float)byteswap_float((float)id1779247671399, big_endian);
        id1779247671742 = (float)byteswap_float((float)id1779247671742, big_endian);
        id1779247671910 = (float)byteswap_float((float)id1779247671910, big_endian);
        id1779247674358 = (float)byteswap_float((float)id1779247674358, big_endian);
        id1779247674526 = (float)byteswap_float((float)id1779247674526, big_endian);
        id1779247674670 = (float)byteswap_float((float)id1779247674670, big_endian);
        id1779247674821 = (float)byteswap_float((float)id1779247674821, big_endian);
        id1779247674973 = (float)byteswap_float((float)id1779247674973, big_endian);
        id1779247675134 = (float)byteswap_float((float)id1779247675134, big_endian);
        id1779247675277 = (float)byteswap_float((float)id1779247675277, big_endian);
        id1779247767358 = (float)byteswap_float((float)id1779247767358, big_endian);
        id1779247767517 = (float)byteswap_float((float)id1779247767517, big_endian);
        id1779247787998 = (uint32_t)byteswap32((uint32_t)id1779247787998, big_endian);
        id1779247788157 = (uint32_t)byteswap32((uint32_t)id1779247788157, big_endian);
        for (size_t i = 0; i < id1779246923917.size(); i++) {id1779246923917[i].set_endian(big_endian);}
        for (size_t i = 0; i < id1779247509008.size(); i++) {id1779247509008[i].set_endian(big_endian);}
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(uint64_t)));
        *(uint64_t*)&buffer[pos] = id1779245056292;
        pos += sizeof(uint64_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779245056988;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779245057748;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779245057916;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779245058237;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779245058404;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779245058564;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779245058716;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(uint32_t)));
        *(uint32_t*)&buffer[pos] = id1779245260428;
        pos += sizeof(uint32_t);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779245260580;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779245260740;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779245260892;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779245261036;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779245261204;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779245261364;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779245331852;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779245332012;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779245332164;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779245332316;
        pos += sizeof(float);

        // 数组序列化
        for (size_t i = 0; i < id1779246923917.size(); i++) {
            std::vector<char> temp = id1779246923917[i].serialize();
            buffer.resize(buffer.size() + temp.size());
            memcpy(&buffer[pos], temp.data(), temp.size());
            pos += temp.size();
        }

        buffer.resize(buffer.size() + size_t(sizeof(uint32_t)));
        *(uint32_t*)&buffer[pos] = id1779247406781;
        pos += sizeof(uint32_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779247407214;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779247407365;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779247407558;
        pos += sizeof(int16_t);

        // 结构体序列化
        std::vector<char> temp_id1779247407862 = id1779247407862.serialize();
        buffer.resize(buffer.size() + temp_id1779247407862.size());
        memcpy(&buffer[pos], temp_id1779247407862.data(), temp_id1779247407862.size());
        pos += temp_id1779247407862.size();

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247408237;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247408526;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247408965;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247409141;
        pos += sizeof(float);

        // 数组序列化
        for (size_t i = 0; i < id1779247509008.size(); i++) {
            std::vector<char> temp = id1779247509008[i].serialize();
            buffer.resize(buffer.size() + temp.size());
            memcpy(&buffer[pos], temp.data(), temp.size());
            pos += temp.size();
        }

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247671399;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247671742;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247671910;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247674358;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247674526;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247674670;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247674821;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247674973;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247675134;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247675277;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247767358;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779247767517;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(uint32_t)));
        *(uint32_t*)&buffer[pos] = id1779247787998;
        pos += sizeof(uint32_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint32_t)));
        *(uint32_t*)&buffer[pos] = id1779247788157;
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
        id1779245056292 = *(uint64_t*)&buffer[pos];
        pos += sizeof(uint64_t);

        id1779245056988 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779245057748 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779245057916 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779245058237 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779245058404 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779245058564 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779245058716 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779245260428 = *(uint32_t*)&buffer[pos];
        pos += sizeof(uint32_t);

        id1779245260580 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779245260740 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779245260892 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779245261036 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779245261204 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779245261364 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779245331852 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779245332012 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779245332164 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779245332316 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 初始化数组大小
        id1779246923917.resize(16);

        // 数组反序列化
        for (size_t i = 0; i < id1779246923917.size(); i++) {
            pos += id1779246923917[i].deserialize(&buffer[pos], size - pos);
        }

        id1779247406781 = *(uint32_t*)&buffer[pos];
        pos += sizeof(uint32_t);

        id1779247407214 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779247407365 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779247407558 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        // 结构体反序列化
        pos += id1779247407862.deserialize(&buffer[pos], size - pos);

        id1779247408237 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779247408526 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779247408965 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779247409141 = *(float*)&buffer[pos];
        pos += sizeof(float);

        // 初始化数组大小
        id1779247509008.resize(16);

        // 数组反序列化
        for (size_t i = 0; i < id1779247509008.size(); i++) {
            pos += id1779247509008[i].deserialize(&buffer[pos], size - pos);
        }

        id1779247671399 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779247671742 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779247671910 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779247674358 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779247674526 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779247674670 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779247674821 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779247674973 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779247675134 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779247675277 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779247767358 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779247767517 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779247787998 = *(uint32_t*)&buffer[pos];
        pos += sizeof(uint32_t);

        id1779247788157 = *(uint32_t*)&buffer[pos];
        pos += sizeof(uint32_t);

        // 返回结果
        return pos;
    }
};

class Response: zmohzycssBase {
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

class Result: zmohzycssBase {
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
class zmohzycss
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
    zmohzycss set_endian(bool big_endian);

    /// @brief 序列化对象
    /// @param command_type 数据类型
    /// @return 序列化缓冲区
    std::vector<char> serialize(zmohzycssCommandType command_type, bool big_endian);

    /// @brief 反序列化对象
    /// @param command_type 数据类型
    /// @param big_endian 是否为大端模式
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    void deserialize(zmohzycssCommandType command_type, bool big_endian, const char* buffer, size_t size);

    /// @brief 打包
    /// @param command_type 数据类型
    /// @param head 头部，返回时会设置head中的datalen字段
    /// @param tail 尾部
    /// @param big_endian 是否为大端模式
    /// @return 打包后的数据缓冲区
    virtual std::vector<char> command_pack(zmohzycssCommandType command_type, Head& head, Tail& tail, bool big_endian);

    /// @brief 解包
    /// @param command_type 数据类型
    /// @param head 头部
    /// @param tail 尾部
    /// @param buffer 输入缓冲区
    /// @param size 输入缓冲区大小
    /// @param big_endian 是否为大端模式
    /// @return 是否解包成功
    virtual bool command_unpack(zmohzycssCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};

// 发送者
class zmohzycssSender: public zmohzycss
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
    std::vector<char> pack(zmohzycssCommandType command_type, Head& head, Tail& tail, bool big_endian);

    /// @brief 解包
    /// @param command_type 数据类型
    /// @param head 头部
    /// @param tail 尾部
    /// @param buffer 输入缓冲区
    /// @param size 输入缓冲区大小
    /// @param big_endian 是否为大端模式
    /// @return 是否解包成功
    bool unpack(zmohzycssCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};

// 接收者
class zmohzycssRecvier: public zmohzycss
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
    std::vector<char> pack(zmohzycssCommandType command_type, Head& head, Tail& tail, bool big_endian);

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
    bool unpack(zmohzycssCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};
}

//恢复字节对齐方式
#pragma pack(pop)

#endif
    