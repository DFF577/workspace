
#ifndef ZMZCDYZYC_H
#define ZMZCDYZYC_H

#include <cstring>
#include <string>
#include <vector>

//设置1字节对齐
#pragma pack(push, 1)

//命名空间
namespace libzmzcdyzyc {

// 检查是不是大端模式
bool is_endian_big(void);

// 枚举
enum zmzcdyzycCommandType {CommandRequest=0,CommandResponse=1,CommandResult=2};

// 基类
class zmzcdyzycBase {
public:
    zmzcdyzycBase(void) {}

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

class Head: zmzcdyzycBase {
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

class Tail: zmzcdyzycBase {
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

class Id1779256940867: zmzcdyzycBase {
public:
    Id1779256940867(void) {
        id1779257027723 = 0;
        id1779257035523 = 0;
        id1779257035732 = 0;
        id1779257040451 = 0;
        id1779257040819 = 0;
        id1779257041283 = 0;
        id1779257048323 = 0;
        id1779257048475 = 0;
    }

public:
    uint64_t id1779257027723:8; //装备指控通信分系统
    uint64_t id1779257035523:8; //照明热管理分系统1
    uint64_t id1779257035732:8; //照明耦合分系统
    uint64_t id1779257040451:8; //照明GY分系统
    uint64_t id1779257040819:8; //照明载车平台分系统
    uint64_t id1779257041283:8; //大气与测量分系统
    uint64_t id1779257048323:8; //AXP分系统
    uint64_t id1779257048475:8; //照明热管理分系统2
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779257027723 = (uint64_t)byteswap64((uint64_t)id1779257027723, big_endian);
        id1779257035523 = (uint64_t)byteswap64((uint64_t)id1779257035523, big_endian);
        id1779257035732 = (uint64_t)byteswap64((uint64_t)id1779257035732, big_endian);
        id1779257040451 = (uint64_t)byteswap64((uint64_t)id1779257040451, big_endian);
        id1779257040819 = (uint64_t)byteswap64((uint64_t)id1779257040819, big_endian);
        id1779257041283 = (uint64_t)byteswap64((uint64_t)id1779257041283, big_endian);
        id1779257048323 = (uint64_t)byteswap64((uint64_t)id1779257048323, big_endian);
        id1779257048475 = (uint64_t)byteswap64((uint64_t)id1779257048475, big_endian);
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

class Id1779256941034: zmzcdyzycBase {
public:
    Id1779256941034(void) {
        id1779257049571 = 0;
        id1779257049723 = 0;
        id1779257049874 = 0;
        id1779257050034 = 0;
        id1779257050203 = 0;
        id1779257051434 = 0;
        id1779257051603 = 0;
        id1779257051811 = 0;
    }

public:
    uint64_t id1779257049571:8; //低温释热回路1
    uint64_t id1779257049723:8; //取热释冷回路1
    uint64_t id1779257049874:8; //低温释热回路2
    uint64_t id1779257050034:8; //取热释冷回路2
    uint64_t id1779257050203:8; //低温释热回路3
    uint64_t id1779257051434:8; //取热释冷回路3
    uint64_t id1779257051603:8; //低温释热回路4
    uint64_t id1779257051811:8; //取热释冷回路4
public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779257049571 = (uint64_t)byteswap64((uint64_t)id1779257049571, big_endian);
        id1779257049723 = (uint64_t)byteswap64((uint64_t)id1779257049723, big_endian);
        id1779257049874 = (uint64_t)byteswap64((uint64_t)id1779257049874, big_endian);
        id1779257050034 = (uint64_t)byteswap64((uint64_t)id1779257050034, big_endian);
        id1779257050203 = (uint64_t)byteswap64((uint64_t)id1779257050203, big_endian);
        id1779257051434 = (uint64_t)byteswap64((uint64_t)id1779257051434, big_endian);
        id1779257051603 = (uint64_t)byteswap64((uint64_t)id1779257051603, big_endian);
        id1779257051811 = (uint64_t)byteswap64((uint64_t)id1779257051811, big_endian);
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

class Request: zmzcdyzycBase {
public:
    Request(void) {
        id1779256939475 = 0;
    }

public:
    uint64_t id1779256939475; //时间戳
    Id1779256940867 id1779256940867;
    Id1779256941034 id1779256941034;

public:
    /// @brief 设置大小端
    /// @param big_endian 是否为大端模式
    void set_endian(bool big_endian) {
        id1779256939475 = (uint64_t)byteswap64((uint64_t)id1779256939475, big_endian);
    }

    /// @brief 序列化对象
    /// @return 序列化缓冲区
    std::vector<char> serialize(void) {
        // 初始化缓冲区起始位置
        std::vector<char> buffer;
        size_t pos = 0;

        // 序列化
        buffer.resize(buffer.size() + size_t(sizeof(uint64_t)));
        *(uint64_t*)&buffer[pos] = id1779256939475;
        pos += sizeof(uint64_t);

        // 结构体序列化
        std::vector<char> temp_id1779256940867 = id1779256940867.serialize();
        buffer.resize(buffer.size() + temp_id1779256940867.size());
        memcpy(&buffer[pos], temp_id1779256940867.data(), temp_id1779256940867.size());
        pos += temp_id1779256940867.size();

        // 结构体序列化
        std::vector<char> temp_id1779256941034 = id1779256941034.serialize();
        buffer.resize(buffer.size() + temp_id1779256941034.size());
        memcpy(&buffer[pos], temp_id1779256941034.data(), temp_id1779256941034.size());
        pos += temp_id1779256941034.size();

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
        id1779256939475 = *(uint64_t*)&buffer[pos];
        pos += sizeof(uint64_t);

        // 结构体反序列化
        pos += id1779256940867.deserialize(&buffer[pos], size - pos);

        // 结构体反序列化
        pos += id1779256941034.deserialize(&buffer[pos], size - pos);

        // 返回结果
        return pos;
    }
};

class Response: zmzcdyzycBase {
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

class Result: zmzcdyzycBase {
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
class zmzcdyzyc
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
    zmzcdyzyc set_endian(bool big_endian);

    /// @brief 序列化对象
    /// @param command_type 数据类型
    /// @return 序列化缓冲区
    std::vector<char> serialize(zmzcdyzycCommandType command_type, bool big_endian);

    /// @brief 反序列化对象
    /// @param command_type 数据类型
    /// @param big_endian 是否为大端模式
    /// @param buffer 缓冲区
    /// @param size 缓冲区长度
    void deserialize(zmzcdyzycCommandType command_type, bool big_endian, const char* buffer, size_t size);

    /// @brief 打包
    /// @param command_type 数据类型
    /// @param head 头部，返回时会设置head中的datalen字段
    /// @param tail 尾部
    /// @param big_endian 是否为大端模式
    /// @return 打包后的数据缓冲区
    virtual std::vector<char> command_pack(zmzcdyzycCommandType command_type, Head& head, Tail& tail, bool big_endian);

    /// @brief 解包
    /// @param command_type 数据类型
    /// @param head 头部
    /// @param tail 尾部
    /// @param buffer 输入缓冲区
    /// @param size 输入缓冲区大小
    /// @param big_endian 是否为大端模式
    /// @return 是否解包成功
    virtual bool command_unpack(zmzcdyzycCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};

// 发送者
class zmzcdyzycSender: public zmzcdyzyc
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
    std::vector<char> pack(zmzcdyzycCommandType command_type, Head& head, Tail& tail, bool big_endian);

    /// @brief 解包
    /// @param command_type 数据类型
    /// @param head 头部
    /// @param tail 尾部
    /// @param buffer 输入缓冲区
    /// @param size 输入缓冲区大小
    /// @param big_endian 是否为大端模式
    /// @return 是否解包成功
    bool unpack(zmzcdyzycCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};

// 接收者
class zmzcdyzycRecvier: public zmzcdyzyc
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
    std::vector<char> pack(zmzcdyzycCommandType command_type, Head& head, Tail& tail, bool big_endian);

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
    bool unpack(zmzcdyzycCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian);
};
}

//恢复字节对齐方式
#pragma pack(pop)

#endif
    