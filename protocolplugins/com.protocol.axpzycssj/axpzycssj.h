
#ifndef AXPZYCSSJ_H
#define AXPZYCSSJ_H

#include <cstring>
#include <string>
#include <vector>

//设置1字节对齐
#pragma pack(push, 1)

//命名空间
namespace libaxpzycssj {

// 检查是不是大端模式
bool is_endian_big(void);

// 枚举
enum axpzycssjCommandType {CommandRequest=0,CommandResponse=1,CommandResult=2};

// 基类
class axpzycssjBase {
public:
    axpzycssjBase(void) {}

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

class Head: axpzycssjBase {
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

class Tail: axpzycssjBase {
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

class Request: axpzycssjBase {
public:
    Request(void) {
        id1779241805498 = 0;
        id1779241806986 = 0;
        id1779241807138 = 0;
        id1779241807290 = 0;
        id1779241807450 = 0;
        id1779241807594 = 0;
        id1779241807754 = 0;
        id1779241807907 = 0;
        id1779241808050 = 0;
        id1779241808187 = 0;
        id1779241808330 = 0;
        id1779241893715 = 0;
        id1779241893858 = 0;
        id1779241894011 = 0;
        id1779241894170 = 0;
        id1779241894322 = 0;
        id1779241894466 = 0;
        id1779241939050 = 0;
        id1779241939226 = 0;
        id1779241959098 = 0;
        id1779241959459 = 0;
        id1779241959611 = 0;
        id1779241959770 = 0;
        id1779241959922 = 0;
        id1779241960066 = 0;
        id1779241960226 = 0;
        id1779241960379 = 0;
        id1779241960538 = 0;
    }

public:
    uint64_t id1779241805498; //时间戳
    int32_t id1779241806986; //自检状态
    uint32_t id1779241807138; //操作状态反馈
    float id1779241807290; //太阳夹角/deg
    float id1779241807450; //太阳方位/deg
    float id1779241807594; //太阳俯仰/deg
    float id1779241807754; //惯导站址高程/米
    float id1779241807907; //惯导站址：东经/deg
    float id1779241808050; //站址：北纬/deg
    float id1779241808187; //惯导姿态航向角/deg
    float id1779241808330; //姿态纵摇角/deg
    float id1779241893715; //姿态横摇角/deg
    uint16_t id1779241893858; //天光强度
    uint8_t id1779241894011; //是否具备CG条件
    uint8_t id1779241894170; //AXP舱内通道环控达标
    float id1779241894322; //次镜调焦AO参数
    uint32_t id1779241894466; //舱3（AXP）内通道洁净度
    int16_t id1779241939050; //舱3（AXP）内部压力
    int16_t id1779241939226; //舱3（AXP）外部压力
    int16_t id1779241959098; //舱3（AXP）内通道温度
    int16_t id1779241959459; //舱3（AXP）内通道湿度
    float id1779241959611; //光稳镜脱靶量X（urad）
    float id1779241959770; //光稳镜脱靶量Y（urad）
    int32_t id1779241959922; //电磁阀状态
    uint8_t id1779241960066; //FTV滤光片档位
    uint8_t id1779241960226; //FIR滤光片档位
    uint8_t id1779241960379; //CTV滤光片档位
    uint8_t id1779241960538; //CIR滤光片档位
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779241805498 = (uint64_t)byteswap64((uint64_t)id1779241805498, big_endian);
        id1779241806986 = (int32_t)byteswap32((uint32_t)id1779241806986, big_endian);
        id1779241807138 = (uint32_t)byteswap32((uint32_t)id1779241807138, big_endian);
        id1779241807290 = (float)byteswap_float((float)id1779241807290, big_endian);
        id1779241807450 = (float)byteswap_float((float)id1779241807450, big_endian);
        id1779241807594 = (float)byteswap_float((float)id1779241807594, big_endian);
        id1779241807754 = (float)byteswap_float((float)id1779241807754, big_endian);
        id1779241807907 = (float)byteswap_float((float)id1779241807907, big_endian);
        id1779241808050 = (float)byteswap_float((float)id1779241808050, big_endian);
        id1779241808187 = (float)byteswap_float((float)id1779241808187, big_endian);
        id1779241808330 = (float)byteswap_float((float)id1779241808330, big_endian);
        id1779241893715 = (float)byteswap_float((float)id1779241893715, big_endian);
        id1779241893858 = (uint16_t)byteswap16((uint16_t)id1779241893858, big_endian);
        id1779241894011 = (uint8_t)byteswap32((uint32_t)id1779241894011, big_endian);
        id1779241894170 = (uint8_t)byteswap32((uint32_t)id1779241894170, big_endian);
        id1779241894322 = (float)byteswap_float((float)id1779241894322, big_endian);
        id1779241894466 = (uint32_t)byteswap32((uint32_t)id1779241894466, big_endian);
        id1779241939050 = (int16_t)byteswap16((uint16_t)id1779241939050, big_endian);
        id1779241939226 = (int16_t)byteswap16((uint16_t)id1779241939226, big_endian);
        id1779241959098 = (int16_t)byteswap16((uint16_t)id1779241959098, big_endian);
        id1779241959459 = (int16_t)byteswap16((uint16_t)id1779241959459, big_endian);
        id1779241959611 = (float)byteswap_float((float)id1779241959611, big_endian);
        id1779241959770 = (float)byteswap_float((float)id1779241959770, big_endian);
        id1779241959922 = (int32_t)byteswap32((uint32_t)id1779241959922, big_endian);
        id1779241960066 = (uint8_t)byteswap32((uint32_t)id1779241960066, big_endian);
        id1779241960226 = (uint8_t)byteswap32((uint32_t)id1779241960226, big_endian);
        id1779241960379 = (uint8_t)byteswap32((uint32_t)id1779241960379, big_endian);
        id1779241960538 = (uint8_t)byteswap32((uint32_t)id1779241960538, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(uint64_t)));
        *(uint64_t*)&buffer[pos] = id1779241805498;
        pos += sizeof(uint64_t);

        buffer.resize(buffer.size() + size_t(sizeof(int32_t)));
        *(int32_t*)&buffer[pos] = id1779241806986;
        pos += sizeof(int32_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint32_t)));
        *(uint32_t*)&buffer[pos] = id1779241807138;
        pos += sizeof(uint32_t);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779241807290;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779241807450;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779241807594;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779241807754;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779241807907;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779241808050;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779241808187;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779241808330;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779241893715;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(uint16_t)));
        *(uint16_t*)&buffer[pos] = id1779241893858;
        pos += sizeof(uint16_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779241894011;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779241894170;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779241894322;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(uint32_t)));
        *(uint32_t*)&buffer[pos] = id1779241894466;
        pos += sizeof(uint32_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779241939050;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779241939226;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779241959098;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(int16_t)));
        *(int16_t*)&buffer[pos] = id1779241959459;
        pos += sizeof(int16_t);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779241959611;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(float)));
        *(float*)&buffer[pos] = id1779241959770;
        pos += sizeof(float);

        buffer.resize(buffer.size() + size_t(sizeof(int32_t)));
        *(int32_t*)&buffer[pos] = id1779241959922;
        pos += sizeof(int32_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779241960066;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779241960226;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779241960379;
        pos += sizeof(uint8_t);

        buffer.resize(buffer.size() + size_t(sizeof(uint8_t)));
        *(uint8_t*)&buffer[pos] = id1779241960538;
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
        id1779241805498 = *(uint64_t*)&buffer[pos];
        pos += sizeof(uint64_t);

        id1779241806986 = *(int32_t*)&buffer[pos];
        pos += sizeof(int32_t);

        id1779241807138 = *(uint32_t*)&buffer[pos];
        pos += sizeof(uint32_t);

        id1779241807290 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779241807450 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779241807594 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779241807754 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779241807907 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779241808050 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779241808187 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779241808330 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779241893715 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779241893858 = *(uint16_t*)&buffer[pos];
        pos += sizeof(uint16_t);

        id1779241894011 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779241894170 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779241894322 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779241894466 = *(uint32_t*)&buffer[pos];
        pos += sizeof(uint32_t);

        id1779241939050 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779241939226 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779241959098 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779241959459 = *(int16_t*)&buffer[pos];
        pos += sizeof(int16_t);

        id1779241959611 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779241959770 = *(float*)&buffer[pos];
        pos += sizeof(float);

        id1779241959922 = *(int32_t*)&buffer[pos];
        pos += sizeof(int32_t);

        id1779241960066 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779241960226 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779241960379 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        id1779241960538 = *(uint8_t*)&buffer[pos];
        pos += sizeof(uint8_t);

        // 返回结果
        return pos;
    }
};

class Response: axpzycssjBase {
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

class Result: axpzycssjBase {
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
class axpzycssj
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
    axpzycssj set_endian(bool big_endian);

    /// @brief 序列化对象
    /// @param command_type 数据类型
    /// @return 序列化缓冲区
    std::vector<char> serialize(axpzycssjCommandType command_type, bool big_endian);

    /// @brief 反序列化对象
    /// @param command_type 数据类型
    /// @param big_endian 是否为大端模式
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    void deserialize(axpzycssjCommandType command_type, bool big_endian, const char* buffer, size_t size);

    /// @brief 打包
    /// @param command_type 数据类型
    /// @param head 头部，返回时会设置head中的datalen字段
    /// @param tail 尾部
    /// @param big_endian 是否为大端模式
    /// @return 打包后的数据缓冲区
    virtual std::vector<char> command_pack(axpzycssjCommandType command_type, Head& head, Tail& tail, bool big_endian);

    /// @brief 解包
    /// @param command_type 数据类型
    /// @param head 头部
    /// @param tail 尾部
    /// @param buffer 输入缓冲区
    /// @param size 输入缓冲区大小
    /// @param big_endian 是否为大端模式
    /// @return 是否解包成功
    virtual bool command_unpack(axpzycssjCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};

// 发送者
class axpzycssjSender: public axpzycssj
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
    std::vector<char> pack(axpzycssjCommandType command_type, Head& head, Tail& tail, bool big_endian);

    /// @brief 解包
    /// @param command_type 数据类型
    /// @param head 头部
    /// @param tail 尾部
    /// @param buffer 输入缓冲区
    /// @param size 输入缓冲区大小
    /// @param big_endian 是否为大端模式
    /// @return 是否解包成功
    bool unpack(axpzycssjCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};

// 接收者
class axpzycssjRecvier: public axpzycssj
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
    std::vector<char> pack(axpzycssjCommandType command_type, Head& head, Tail& tail, bool big_endian);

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
    bool unpack(axpzycssjCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};
}

//恢复字节对齐方式
#pragma pack(pop)

#endif
    