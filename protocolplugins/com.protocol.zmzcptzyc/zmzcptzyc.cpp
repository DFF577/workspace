
#include <stdio.h>
#include <cstring>
#include <vector>
#include "zmzcptzyc.h"

namespace libzmzcptzyc {

// 大小端测试
union EndianTest {int data; char c[sizeof(int)];};

// 检查是不是大端模式
bool is_endian_big(void) {
    EndianTest test; test.data = 1;
    return test.c[0] == 0 ? true : false;
}



// 计算校验和
int32_t zmzcptzyc::checksum(const char* ibuf, size_t ilen) {
    // 参数检查
    if (ibuf == nullptr || ilen <= 0) return 0;
    int32_t sum = 0;

    // 计算校验和
    for (size_t i = 0; i < ilen; i++) sum += int32_t(ibuf[i]);
    return sum;
}

// 设置大小端
zmzcptzyc zmzcptzyc::set_endian(bool big_endian) {
    zmzcptzyc obj = *this;
    m_response.set_endian(big_endian);
    m_request.set_endian(big_endian);
    m_result.set_endian(big_endian);
    return obj;
};

// 序列化
std::vector<char> zmzcptzyc::serialize(zmzcptzycCommandType command_type, bool big_endian) {
    // 设置大小端
    zmzcptzyc obj = set_endian(big_endian);
    std::vector<char> buffer;
    
    // 序列化
    switch (command_type) {
    case CommandResponse: buffer = obj.m_response.serialize(); break;
    case CommandRequest: buffer = obj.m_request.serialize(); break;
    case CommandResult: buffer = obj.m_result.serialize(); break;
    }

    // 返回结果
    return buffer;
}

// 反序列化
void zmzcptzyc::deserialize(zmzcptzycCommandType command_type, bool big_endian, const char* buffer, size_t size) {
    // 反序列化
    switch (command_type) {
    case CommandResponse: m_response.deserialize(buffer, size); break;
    case CommandRequest: m_request.deserialize(buffer, size); break;
    case CommandResult: m_result.deserialize(buffer, size); break;
    }

    // 设置大小端
    m_response.set_endian(big_endian);
    m_request.set_endian(big_endian);
    m_result.set_endian(big_endian);
}

// 数据打包
std::vector<char> zmzcptzyc::command_pack(zmzcptzycCommandType command_type, Head& head, Tail& tail, bool big_endian) {
    // 输出缓冲区
    std::vector<char> data, body;

    // 缓冲区
    body = serialize(command_type, big_endian);
    if (body.empty()) return data;

    // 计算头部、数据、尾部偏移
    size_t head_pos = 0;
    size_t body_pos = sizeof(Head);
    size_t tail_pos = sizeof(Head) + body.size();

    // 初始化缓冲区
    data.resize(sizeof(Head) + body.size() + sizeof(Tail), 0);

    // 设置数据长度
    
    head.set_endian(big_endian);

    // 拷贝数据到缓冲区
    memcpy(&data[head_pos], &head, sizeof(Head));
    memcpy(&data[body_pos], body.data(), body.size());

    // 计算校验和、设置大小端
    
    tail.set_endian(big_endian);

    // 拷贝尾部到缓冲区
    memcpy(&data[tail_pos], &tail, sizeof(Tail));
    return data;
}

// 数据解包
bool zmzcptzyc::command_unpack(zmzcptzycCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian) {
    // 参数检查
    if (size < sizeof(Head) + sizeof(Tail)) return false;
    if (buffer == nullptr || size == 0) return false;

    // 计算头部、数据、尾部偏移
    size_t head_pos = 0;
    size_t body_pos = sizeof(Head);
    size_t tail_pos = size - sizeof(Tail);
    size_t body_len = size - sizeof(Head) - sizeof(Tail);

    // 初始化头部、数据、尾部指针
    Head* head_ptr = (Head*)&buffer[head_pos];
    Tail* tail_ptr = (Tail*)&buffer[tail_pos];
    char* body_ptr = (char*)&buffer[body_pos];

    // 大小端转换
    head_ptr->set_endian(big_endian);
    tail_ptr->set_endian(big_endian);

    // 数据验证
    //if (checksum(buffer, sizeof(Head) + body_len) != tail_ptr->jyw) return false;

    // 保存头部、尾部信息
    head = *head_ptr;
    tail = *tail_ptr;

    // 反序列化
    deserialize(command_type, big_endian, body_ptr, body_len);
    return true;
}



////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// 发送者

// 数据打包
std::vector<char> zmzcptzycSender::pack(Head& head, Tail& tail, bool big_endian) {
    return command_pack(CommandRequest, head, tail, big_endian);
}

// 数据打包
std::vector<char> zmzcptzycSender::pack(zmzcptzycCommandType command_type, Head& head, Tail& tail, bool big_endian) {
    return command_pack(command_type, head, tail, big_endian);
}

// 数据解包
bool zmzcptzycSender::unpack(zmzcptzycCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian) {
    return command_unpack(command_type, head, tail, buffer, size, big_endian);
}



////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// 接收者

// 数据打包
std::vector<char> zmzcptzycRecvier::pack(Head& head, Tail& tail, bool big_endian) {
    return command_pack(CommandResult, head, tail, big_endian);
}

std::vector<char> zmzcptzycRecvier::pack(zmzcptzycCommandType command_type, Head& head, Tail& tail, bool big_endian) {
    return command_pack(command_type, head, tail, big_endian);
}

// 数据解包
bool zmzcptzycRecvier::unpack(Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian) {
    return command_unpack(CommandRequest, head, tail, buffer, size, big_endian);
}

bool zmzcptzycRecvier::unpack(zmzcptzycCommandType command_type, Head& head, Tail& tail, const char* buffer, size_t size, bool big_endian) {
    return command_unpack(command_type, head, tail, buffer, size, big_endian);
}
}
