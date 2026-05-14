#include "DucoCobot.h"
#include "thrift/gen-cpp/RPCRobot.h"
#include <iostream>
#include <map>
#include <mutex>
#ifdef WIN32
#define    WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <WinSock2.h>
#include <stdio.h>
#else
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <pthread.h>
#include <unistd.h>
#include <string>
#endif

#include <thrift/transport/TSocket.h>
#include <thrift/transport/TBufferTransports.h>
#include <thrift/protocol/TBinaryProtocol.h>
#include <thrift/transport/TTransportException.h>
#include "thrift/gen-cpp/RPCRobot.h"
#ifdef WIN32
#include "thrift/windows/GetTimeOfDay.h"
#endif

#ifdef WIN32
#pragma comment(lib,"ws2_32.lib")
#endif

#define PTHREAD_STACK_MIN	           16384
#define APP_STACKSIZE                  4096        /* bytes */
#define APP_PRIORITY                   85
#ifdef __cplusplus
#define CC_STATIC_ASSERT(exp) static_assert (exp, "")
#else
#define CC_STATIC_ASSERT(exp) _Static_assert (exp, "")
#endif
namespace DucoRPC {
static std::string s_err_msg = "";
static std::map< std::string, std::map<int, std::shared_ptr<RPCRobotClient> > > s_client_map;

using namespace apache::thrift;
using namespace apache::thrift::protocol;
using namespace apache::thrift::transport;

OP DucoCobot::_op;
std::vector<PathPoint> DucoCobot::_path_points_internal;
bool DucoCobot::_stop_move_by_path_flag = false;
static std::mutex s_path_points_mutex;

Op change_param(const OP &op)
{
    Op op_;
    op_.trig_io_1 = op.trig_io_1;
    op_.trig_io_2 = op.trig_io_2;
    op_.trig_dist_1 = op.trig_dist_1;
    op_.trig_dist_2 = op.trig_dist_2;
    op_.trig_time_1 = op.trig_time_1;
    op_.trig_time_2 = op.trig_time_2;
    op_.trig_value_1 = op.trig_value_1;
    op_.trig_value_2 = op.trig_value_2;
    op_.time_or_dist_1 = op.time_or_dist_1;
    op_.time_or_dist_2 = op.time_or_dist_2;
    op_.trig_event_1 = op.trig_event_1;
    op_.trig_event_2 = op.trig_event_2;

    op_.__set_trig_io_3( op.trig_io_3);
    op_.__set_trig_dist_3(op.trig_dist_3);
    op_.__set_trig_time_3(op.trig_dist_3);
    op_.__set_trig_event_3(op.trig_event_3);
    op_.__set_trig_value_3(op.trig_value_3);
    op_.__set_time_or_dist_3(op.time_or_dist_3);

    return op_;
}

DucoCobot::DucoCobot(std::string ip, unsigned int port)
{
    _serverIP = ip;
    _socket = std::make_shared<TSocket>(ip, port);
    _socket->setConnTimeout(3000);
    _socket->setKeepAlive(true);
    _transport = std::make_shared<TBufferedTransport>(_socket);
    _protocol = std::make_shared<TBinaryProtocol>(_transport);
    _robot = std::make_shared<RPCRobotClient>(_protocol);
    _idle = true;
}

int32_t DucoCobot::open()
{
    try {
        _transport->open();
    } catch (const std::exception& e) {
        s_err_msg = e.what();
        return -1;
    }
    return 0;
}

int32_t DucoCobot::close()
{
    try {
        _transport->close();
    } catch (const std::exception& e) {
        s_err_msg = e.what();
        return -1;
    }
    return 0;
}

int32_t DucoCobot::power_on(bool block)
{
    return _robot->power_on(block);
}

int32_t DucoCobot::power_off(bool block)
{
    return _robot->power_off(block);
}

int32_t DucoCobot::enable(bool block)
{
    return _robot->enable(block);
}

int32_t DucoCobot::disable(bool block)
{
    return _robot->disable(block);
}

int32_t DucoCobot::shutdown(bool block)
{
    return _robot->shutdown(block);
}

int32_t DucoCobot::stop(bool block)
{
    return _robot->stop(block);
}

int32_t DucoCobot::pause(bool block)
{
    return _robot->pause(block);
}

int32_t DucoCobot::resume(bool block)
{
    return _robot->resume(block);
}

int32_t DucoCobot::get_noneblock_taskstate(int32_t id)
{
    return _robot->get_noneblock_taskstate(id);
}

int32_t DucoCobot::run_program(const std::string & name, bool block)
{
    return _robot->run_program(name,block);
}

int32_t DucoCobot::set_tool_data(const std::string & name, const std::vector<double>& tool_offset, const std::vector<double>& payload, const std::vector<double>& inertia_tensor)
{
    return _robot->set_tool_data(name,tool_offset,payload,inertia_tensor);
}

void DucoCobot::get_tcp_offset(std::vector<double>& _return)
{
    _return.clear();
    _robot->get_tcp_offset(_return);
}

int32_t DucoCobot::set_wobj(const std::string &name, const std::vector<double> &wobj)
{
    return _robot->set_wobj(name, wobj);
}

void DucoCobot::cal_fkine(std::vector<double>& _return, const std::vector<double>& joints_position, const std::vector<double>& tool, const std::vector<double>& wobj)
{
    _robot->cal_fkine(_return, joints_position, tool, wobj);
}

void DucoCobot::cal_ikine(std::vector<double>& _return, const std::vector<double>& p, const std::vector<double>& q_near, const std::vector<double>& tool, const std::vector<double>& wobj)
{
    _robot->cal_ikine(_return, p, q_near, tool, wobj);
}

int32_t DucoCobot::set_digital_output_mode(const int16_t num, const int16_t type, const int32_t freq, const int32_t duty_cycle)
{
    return _robot->set_digital_output_mode(num, type, freq, duty_cycle);
}

int32_t DucoCobot::set_standard_digital_out(int16_t num, bool value, bool block)
{
    return _robot->set_standard_digital_out(num,value,block);
}

int32_t DucoCobot::set_tool_digital_out(int16_t num, bool value, bool block)
{
    return _robot->set_tool_digital_out(num,value,block);
}

bool DucoCobot::get_standard_digital_out(int16_t num)
{
    return _robot->get_standard_digital_out(num);
}

bool DucoCobot::get_standard_digital_in(int16_t num)
{
    return _robot->get_standard_digital_in(num);
}

bool DucoCobot::get_tool_digital_in(int16_t num)
{
    return _robot->get_tool_digital_in(num);
}

bool DucoCobot::get_tool_digital_out(int16_t num)
{
    return _robot->get_tool_digital_out(num);
}

double DucoCobot::get_standard_analog_voltage_in(int16_t num)
{
    return _robot->get_standard_analog_voltage_in(num);
}

double DucoCobot::get_tool_analog_voltage_in(int16_t num)
{
    return _robot->get_tool_analog_voltage_in(num);
}

double DucoCobot::get_standard_analog_current_in(int16_t num)
{
    return _robot->get_standard_analog_current_in(num);
}

void DucoCobot::read_raw_data_485(std::vector<int8_t>& _return, int32_t len)
{
    _return.clear();
    _robot->read_raw_data_485(_return, len);
}

bool DucoCobot::write_raw_data_485(const std::vector<int8_t>& data)
{
    return _robot->write_raw_data_485(data);
}

void DucoCobot::tool_read_raw_data_485(std::vector<int8_t>& _return, int32_t len)
{
    _robot->tool_read_raw_data_485(_return, len);
}

bool DucoCobot::tool_write_raw_data_485(const std::vector<int8_t>& data)
{
    return _robot->tool_write_raw_data_485(data);
}

void DucoCobot::read_raw_data_can(std::vector<int8_t>& _return)
{
    _robot->read_raw_data_can(_return);
}

bool DucoCobot::write_raw_data_can(int32_t id, const std::vector<int8_t>& data)
{
    return _robot->write_raw_data_can(id, data);
}

bool DucoCobot::read_bool_reg(int16_t num)
{
    return _robot->read_bool_reg(num);
}

int32_t DucoCobot::read_word_reg(int16_t num)
{
    return _robot->read_word_reg(num);
}

double DucoCobot::read_float_reg(int16_t num)
{
    return _robot->read_float_reg(num);
}

int32_t DucoCobot::write_bool_reg(int16_t num, bool value)
{
    return _robot->write_bool_reg(num,value);
}

int32_t DucoCobot::write_word_reg(int16_t num, int32_t value)
{
    return _robot->write_word_reg(num,value);
}

int32_t DucoCobot::write_float_reg(int16_t num, double value)
{
    return _robot->write_float_reg(num,value);
}

int32_t DucoCobot::movej(const std::vector<double>& joints_list, double v, double a, double r, bool block, const OP &op, bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->movej(joints_list,v,a,r,block,op_, def_acc);
}

int32_t DucoCobot::movej2(const std::vector<double>& joints_list, double v, double a, double r, bool block, const OP &op, bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->movej2(joints_list,v,a,r,block,op_, def_acc);
}

int32_t DucoCobot::movej_pose(const std::vector<double>& p, double v, double a, double r, const std::vector<double>& q_near, const std::string & tool, const std::string & wobj, bool block, const OP &op, bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->movej_pose(p,v,a,r,q_near,tool,wobj,block, op_, def_acc);
}

int32_t DucoCobot::movej_pose2(const std::vector<double>& p, double v, double a, double r, const std::vector<double>& q_near, const std::string & tool, const std::string & wobj, bool block, const OP &op, bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->movej_pose2(p,v,a,r,q_near,tool,wobj,block, op_, def_acc);
}

int32_t DucoCobot::movel(const std::vector<double> & p, double v, double a, double r, const std::vector<double> & q_near, const std::string& tool, const std::string& wobj, bool block, const OP &op, bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->movel(p,v,a,r,q_near,tool,wobj,block,op_, def_acc);
}

int32_t DucoCobot::movec(const std::vector<double>& p1, const std::vector<double>& p2, double v, double a, double r,int mode, const std::vector<double>& q_near, const std::string & tool, const std::string & wobj, bool block, const OP &op, bool def_acc, double arc_rad)
{
    Op op_ = change_param(op);
    return _robot->movec(p1, p2, v, a, r,mode, q_near, tool, wobj, block,op_, def_acc, arc_rad);
}

int32_t DucoCobot::tcp_move(const std::vector<double> & pose_offset, double v, double a, double r, const std::string& tool, bool block, const OP &op, bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->tcp_move(pose_offset,v,a,r,tool,block,op_, def_acc);
}

int32_t DucoCobot::tcp_move_2p(const std::vector<double> & p1, const std::vector<double> & p2, double v, double a, double r, const std::string& tool, const std::string& wobj, bool block, const OP &op, bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->tcp_move_2p(p1,p2,v,a,r,tool,wobj,block,op_, def_acc);
}

int32_t DucoCobot::wobj_move(const std::vector<double> &pose_offset, double v, double a, double r, const std::string &wobj, bool block, const OP &op, bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->wobj_move(pose_offset, v, a, r, wobj, block, op_, def_acc);
}

int32_t DucoCobot::wobj_move_2p(const std::vector<double> &p1, const std::vector<double> &p2, double v, double a, double r, const std::string &tool, const std::string &wobj, bool block, const OP &op, bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->wobj_move_2p(p1, p2, v, a, r, tool, wobj, block, op_, def_acc);
}

int32_t DucoCobot::spline(const std::vector<std::vector<double>>& pose_list, double v, double a, const std::string & tool, const std::string & wobj, bool block, const OP &op, double r, bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->spline(pose_list,v,a,tool,wobj,block,op_, r, def_acc);
}

int32_t DucoCobot::speedj(const std::vector<double>& joints_list, double a, int32_t time, bool block)
{
    return _robot->speedj(joints_list, a, time, block);
}

int32_t DucoCobot::speedl(const std::vector<double>& pose_list, double a, int32_t time, bool block)
{
    return _robot->speedl(pose_list,a,time,block);
}

int32_t DucoCobot::speed_stop(bool block)
{
    return _robot->speed_stop(block);
}

int32_t DucoCobot::teach_mode(bool block)
{
    return _robot->teach_mode(block);
}

int32_t DucoCobot::end_teach_mode(bool block)
{
    return _robot->end_teach_mode(block);
}

int32_t DucoCobot::servoj(const std::vector<double> & joints_list, double v, double a, bool block, double kp, double kd, double smooth_vel, double smooth_acc)
{
    return _robot->servoj(joints_list,v,a,block,kp,kd,smooth_vel,smooth_acc);
}

int32_t DucoCobot::servoj_pose(const std::vector<double> & pose_list, double v, double a, const std::vector<double> & q_near, const std::string& tool, const std::string& wobj, bool block, double kp, double kd, double smooth_vel, double smooth_acc)
{
    return _robot->servoj_pose(pose_list, v, a, q_near, tool, wobj, block, kp, kd, smooth_vel, smooth_acc);
}

int32_t DucoCobot::servo_tcp(const std::vector<double> &pose_offset, double v, double a, const std::string &tool, bool block, double kp, double kd, double smooth_vel, double smooth_acc)
{
    return _robot->servo_tcp(pose_offset, v, a, tool, block, kp, kd, smooth_vel, smooth_acc);
}

int32_t DucoCobot::servol(const std::vector<double> &pose_list, double v, double a, const std::vector<double> &q_near, const std::string &tool, const std::string &wobj, bool block, double kp, double kd, double smooth_vel, double smooth_acc)
{
    return _robot->servol(pose_list, v, a, q_near, tool, wobj, block, kp, kd, smooth_vel, smooth_acc);
}

void DucoCobot::log_info(const std::string & message)
{
    _robot->log_info(message);
}

void DucoCobot::log_error(const std::string & message)
{
    _robot->log_error(message);
}

void DucoCobot::get_last_error(std::vector<std::string> & _return)
{
    _robot->get_last_error(_return);
}

int32_t DucoCobot::simulation(bool sim, bool block)
{
    return _robot->simulation(sim, block);
}

bool DucoCobot::get_simulation_state()
{
    return _robot->get_simulation_state();
}

int32_t DucoCobot::speed(double val)
{
    return _robot->speed(val);
}

void DucoCobot::get_robot_state(std::vector<int8_t>& _return)
{
    _return.clear();
    _robot->get_robot_state(_return);
}

void DucoCobot::get_flange_pose_cmd(std::vector<double> &_return)
{
    _return.clear();
    _robot->get_flange_pose_cmd(_return);
}

void DucoCobot::get_flange_speed_cmd(std::vector<double> &_return)
{
    _return.clear();
    _robot->get_flange_speed_cmd(_return);
}

void DucoCobot::get_flange_acceleration_cmd(std::vector<double> &_return)
{
    _return.clear();
    _robot->get_flange_acceleration_cmd(_return);
}

void DucoCobot::get_flange_pose(std::vector<double>& _return)
{
    _return.clear();
    _robot->get_flange_pose(_return);
}

void DucoCobot::get_flange_speed(std::vector<double>& _return)
{
    _return.clear();
    _robot->get_flange_speed(_return);
}

void DucoCobot::get_flange_acceleration(std::vector<double>& _return)
{
    _return.clear();
    _robot->get_flange_acceleration(_return);
}

void DucoCobot::get_tcp_pose_command(std::vector<double> &_return)
{
    _return.clear();
    _robot->get_tcp_pose_command(_return);
}

void DucoCobot::get_tcp_speed_command(std::vector<double> &_return)
{
    _return.clear();
    _robot->get_tcp_speed_command(_return);
}

void DucoCobot::get_tcp_acceleration_command(std::vector<double> &_return)
{
    _return.clear();
    _robot->get_tcp_acceleration_command(_return);
}

void DucoCobot::get_tcp_pose(std::vector<double>& _return)
{
    _return.clear();
    _robot->get_tcp_pose(_return);
}

void DucoCobot::get_tcp_speed(std::vector<double>& _return)
{
    _return.clear();
    _robot->get_tcp_speed(_return);
}

void DucoCobot::get_tcp_acceleration(std::vector<double>& _return)
{
    _return.clear();
    _robot->get_tcp_acceleration(_return);
}

void DucoCobot::get_tcp_force(std::vector<double>& _return)
{
    _return.clear();
    _robot->get_tcp_force(_return);
}

void DucoCobot::get_actual_joints_position(std::vector<double>& _return)
{
    _return.clear();
    _robot->get_actual_joints_position(_return);
}

void DucoCobot::get_target_joints_position(std::vector<double>& _return)
{
    _return.clear();
    _robot->get_target_joints_position(_return);
}

void DucoCobot::get_actual_joints_speed(std::vector<double>& _return)
{
    _return.clear();
    _robot->get_actual_joints_speed(_return);
}

void DucoCobot::get_target_joints_speed(std::vector<double>& _return)
{
    _return.clear();
    _robot->get_target_joints_speed(_return);
}

void DucoCobot::get_actual_joints_acceleration(std::vector<double>& _return)
{
    _return.clear();
    _robot->get_actual_joints_acceleration(_return);
}

void DucoCobot::get_target_joints_acceleration(std::vector<double>& _return)
{
    _return.clear();
    _robot->get_target_joints_acceleration(_return);
}

void DucoCobot::get_actual_joints_torque(std::vector<double> & _return)
{
    _return.clear();
    _robot->get_actual_joints_torque(_return);
}

void DucoCobot::get_target_joints_torque(std::vector<double> & _return)
{
    _robot->get_target_joints_torque(_return);
}

int32_t DucoCobot::stop_record_track()
{
    return _robot->stop_record_track();
}

int32_t DucoCobot::start_record_track(const std::string& name, int32_t mode, const std::string& tool, const std::string& wobj)
{
    double interval = 5;
    if(mode == 1)
        interval = 0.5;

    return _robot->start_record_track(name, mode, tool, wobj, interval);
}

int32_t DucoCobot::collision_detect(int32_t value)
{
    return _robot->collision_detect(value);
}

int32_t DucoCobot::replay(const std::string& name, int32_t value, int32_t mode)
{
    return _robot->replay(name, value, mode);
}

int32_t DucoCobot::set_load_data(const std::vector<double> & value)
{
    return _robot->set_load_data(value);
}

int32_t DucoCobot::fc_start()
{
    return _robot->fc_start();
}

int32_t DucoCobot::fc_stop()
{
    return _robot->fc_stop();
}

int32_t DucoCobot::fc_config(const std::vector<bool> & direction, const std::vector<double> & ref_ft, const std::vector<double> & damp, const std::vector<double> & max_vel, const std::vector<double> & dead_zone, const std::string& toolname, const std::string& wobjname, int32_t type, std::vector<double> stiff, const std::vector<double> mass)
{
    return _robot->fc_config(direction, ref_ft, damp, max_vel, dead_zone, toolname, wobjname, type, stiff, mass);
}

int32_t DucoCobot::fc_move(bool block)
{
    return _robot->fc_move(block);
}

int32_t DucoCobot::fc_guard_act(const std::vector<bool> & direction, const std::vector<double> & ref_ft, const std::string& toolname, const std::string& wobjname, int32_t type, int32_t force_property)
{
    return _robot->fc_guard_act(direction, ref_ft, toolname, wobjname, type, force_property);
}

int32_t DucoCobot::fc_guard_deact()
{
    return _robot->fc_guard_deact();
}

int32_t DucoCobot::fc_force_set_value(const std::vector<bool> & direction, const std::vector<double> & ref_ft)
{
    return _robot->fc_force_set_value(direction, ref_ft);
}

int32_t DucoCobot::fc_wait_pos(const std::vector<double> & middle, const std::vector<double> & range, bool absolute, int32_t duration, int32_t timeout)
{
    return _robot->fc_wait_pos(middle, range, absolute, duration, timeout);
}

int32_t DucoCobot::fc_wait_vel(const std::vector<double> & middle, const std::vector<double> & range, bool absolute, int32_t duration, int32_t timeout)
{
    return _robot->fc_wait_vel(middle, range, absolute, duration, timeout);
}

int32_t DucoCobot::fc_wait_ft(const std::vector<double> & middle, const std::vector<double> & range, bool absolute, int32_t duration, int32_t timeout)
{
    return _robot->fc_wait_ft(middle, range, absolute, duration, timeout);
}

int32_t DucoCobot::fc_wait_logic(const std::vector<int32_t> & value)
{
    return _robot->fc_wait_logic(value);
}

void DucoCobot::fc_get_ft(std::vector<double> & _return)
{
    _robot->fc_get_ft(_return);
}

bool DucoCobot::fc_mode_is_active()
{
    return _robot->fc_mode_is_active();
}

int32_t DucoCobot::modbus_read(const std::string& signal_name, int32_t offset)
{
    return _robot->modbus_read(signal_name, offset);
}

int32_t DucoCobot::modbus_write(const std::string& signal_name, int32_t value, int32_t offset)
{
    return _robot->modbus_write(signal_name, value, offset);
}

void DucoCobot::modbus_set_frequency(const std::string& signal_name, int32_t frequence)
{
    _robot->modbus_set_frequency(signal_name, frequence);
}

int32_t DucoCobot::move_circle(const std::vector<double> & p1, const std::vector<double> & p2, double v, double a, double r, bool mode, const std::vector<double> & q_near, const std::string& tool, const std::string& wobj, bool block, const OP &op, bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->move_circle(p1, p2, v, a, r, mode, q_near, tool, wobj, block, op_, def_acc);
}

bool DucoCobot::tool_write_raw_data_485_h(const std::vector<int8_t> & data, const std::vector<int8_t> & head)
{
    return _robot->tool_write_raw_data_485_h(data, head);
}

bool DucoCobot::tool_write_raw_data_485_ht(const std::vector<int8_t> & data, const std::vector<int8_t> & head, const std::vector<int8_t> & tail)
{
    return _robot->tool_write_raw_data_485_ht(data, head, tail);
}

void DucoCobot::tool_read_raw_data_485_h(std::vector<int8_t> & _return, const std::vector<int8_t> & head, int32_t len)
{
    _robot->tool_read_raw_data_485_h(_return, head, len);
}

void DucoCobot::tool_read_raw_data_485_ht(std::vector<int8_t> & _return, const std::vector<int8_t> & head, const std::vector<int8_t> & tail)
{
    _robot->tool_read_raw_data_485_ht(_return, head, tail);
}

bool DucoCobot::write_raw_data_485_h(const std::vector<int8_t> & data, const std::vector<int8_t> & head)
{
    return _robot->write_raw_data_485_h(data, head);
}

bool DucoCobot::write_raw_data_485_ht(const std::vector<int8_t> & data, const std::vector<int8_t> & head, const std::vector<int8_t> & tail)
{
    return _robot->write_raw_data_485_ht(data, head, tail);
}

void DucoCobot::read_raw_data_485_ht(std::vector<int8_t> & _return, const std::vector<int8_t> & head, const std::vector<int8_t> & tail)
{
    _robot->read_raw_data_485_ht(_return, head, tail);
}

void DucoCobot::read_raw_data_485_h(std::vector<int8_t> & _return, const std::vector<int8_t> & head, int32_t len)
{
    _robot->read_raw_data_485_h(_return, head, len);
}

bool DucoCobot::get_function_digital_in(int16_t num)
{
    return _robot->get_function_digital_in(num);
}

bool DucoCobot::get_function_digital_out(int16_t num)
{
    return _robot->get_function_digital_out(num);
}

bool DucoCobot::get_function_reg_in(int16_t num)
{
    return _robot->get_function_reg_in(num);
}

bool DucoCobot::get_function_reg_out(int16_t num)
{
    return _robot->get_function_reg_out(num);
}

int32_t DucoCobot::set_wobj_offset(const std::vector<double> & wobj, bool active)
{
    return _robot->set_wobj_offset(wobj, active);
}

int32_t DucoCobot::enable_speed_optimization()
{
    return _robot->enable_speed_optimization();
}

int32_t DucoCobot::disable_speed_optimization()
{
    return _robot->disable_speed_optimization();
}

int32_t DucoCobot::set_system_value_bool(const std::string &name, bool value)
{
    return _robot->set_system_value_bool(name, value);
}

int32_t DucoCobot::set_system_value_double(const std::string &name, double value)
{
    return _robot->set_system_value_double(name, value);
}

int32_t DucoCobot::set_system_value_str(const std::string &name, const std::string &value)
{
    return _robot->set_system_value_str(name, value);
}

int32_t DucoCobot::set_system_value_list(const std::string &name, const std::vector<double> &value)
{
    return _robot->set_system_value_list(name, value);
}

bool DucoCobot::get_system_value_bool(const std::string &name)
{
    return _robot->get_system_value_bool(name);
}

double DucoCobot::get_system_value_double(const std::string &name)
{
    return _robot->get_system_value_double(name);
}

void DucoCobot::get_system_value_str(std::string &_return, const std::string &name)
{
    return _robot->get_system_value_str(_return, name);
}

void DucoCobot::get_system_value_list(std::vector<double> &_return, const std::string &name)
{
    return _robot->get_system_value_list(_return, name);
}

int32_t DucoCobot::trackEnqueue(const std::vector<std::vector<double> > &track, bool block)
{
    return _robot->trackEnqueue(track, block);
}

int32_t DucoCobot::trackClearQueue()
{
    return _robot->trackClearQueue();
}

int32_t DucoCobot::getQueueSize()
{
    return _robot->getQueueSize();
}

int32_t DucoCobot::trackJointMotion(double speed, double acc, bool block)
{
    return _robot->trackJointMotion(speed, acc, block);
}

int32_t DucoCobot::trackCartMotion(double speed, double acc, bool block, const std::string &tool, const std::string &wobj)
{
    return _robot->trackCartMotion(speed, acc, block, tool, wobj, 0.005);
}

void DucoCobot::rpc_heartbeat(int32_t time)
{
    _robot->rpc_heartbeat(time);
}

int32_t DucoCobot::move_spiral(const std::vector<double> & p1, const std::vector<double> & p2, double rev, double len, double r, int32_t mode, double v, double a, const std::vector<double> & q_near, const std::string& tool, const std::string& wobj, bool block, const OP &op, bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->move_spiral(p1, p2, rev, len, r, mode, v, a, q_near, tool, wobj, block, op_, def_acc);
}

int32_t DucoCobot::enable_acc_optimization()
{
    return _robot->enable_acc_optimization();
}

int32_t DucoCobot::disable_acc_optimization()
{
    return _robot->disable_acc_optimization();
}

int32_t DucoCobot::set_standard_analog_voltage_out(int16_t num, double value, bool block)
{
    return _robot->set_standard_analog_voltage_out(num, value, block);
}

int32_t DucoCobot::set_standard_analog_current_out(int16_t num, double value, bool block)
{
    return _robot->set_standard_analog_current_out(num, value, block);
}

int32_t DucoCobot::set_baudrate_485(int32_t value, bool block)
{
    return _robot->set_baudrate_485(value, block);
}

int32_t DucoCobot::set_baudrate_can(int32_t value, bool block)
{
    return _robot->set_baudrate_can(value, block);
}

int32_t DucoCobot::set_analog_output_mode(int16_t num, int32_t mode, bool block)
{
    return _robot->set_analog_output_mode(num, mode, block);
}

bool DucoCobot::robotmoving()
{
    return _robot->robotmoving();
}

int32_t DucoCobot::modbus_write_multiple_coils(const std::string &name, int32_t offset, int32_t len, const std::vector<int8_t> &byte_list)
{
    return _robot->modbus_write_multiple_coils(name, offset, len, byte_list);
}

int32_t DucoCobot::modbus_write_multiple_regs(const std::string &name, int32_t offset, int32_t len, const std::vector<int16_t> &word_list)
{
    return _robot->modbus_write_multiple_regs(name, offset, len, word_list);
}

std::vector<int8_t> DucoCobot::modbus_read_multiple_coils(const std::string &name, const int32_t offset, const int32_t len)
{
    std::vector<int8_t> rlt;
    _robot->modbus_read_multiple_coils(rlt, name, len, offset);
    return rlt;
}

std::vector<int16_t> DucoCobot::modbus_read_multiple_regs(const std::string &name, const int32_t offset, const int32_t len)
{
    std::vector<int16_t> rlt;
    _robot->modbus_read_multiple_regs(rlt, name, len, offset);
    return rlt;
}

void DucoCobot::get_current_project(std::string &project_path)
{
    _robot->get_current_project(project_path);
}

void DucoCobot::get_files_list(std::map<std::string, int32_t> &fileslist, const std::string &path)
{
    _robot->get_files_list(fileslist, path);
}

std::string DucoCobot::get_version()
{
    std::string version("4.6.0");
    return version;
}

void DucoCobot::getRobotStatus(RobotStatusList &status)
{
    RobotStatus robot_status;
    status.slaveReady.clear();
    status.jointExpectPosition.clear();
    status.jointExpectVelocity.clear();
    status.jointExpectAccelera.clear();
    status.jointActualPosition.clear();
    status.jointActualVelocity.clear();
    status.jointActualAccelera.clear();
    status.jointActualCurrent.clear();
    status.jointTemperature.clear();
    status.driverTemperature.clear();
    status.cartActualAccelera.clear();
    status.cartActualPosition.clear();
    status.cartActualVelocity.clear();
    status.cartExpectAccelera.clear();
    status.cartExpectPosition.clear();
    status.cartExpectVelocity.clear();
    _robot->getRobotStatus(robot_status);
    status.collision = robot_status.collision;
    status.robotError = robot_status.robotError;
    status.robotState = robot_status.robotState;
    status.collisionAxis = robot_status.collisionAxis;
    status.emcStopSignal = robot_status.emcStopSignal;
    status.jointAuxiliaryPosition.clear();
    status.jointDynamicTorque.clear();
    status.jointGravityTorque.clear();
    status.jointActualTorque.clear();
    status.jointExtraTorque.clear();

    for (unsigned int i = 0; i < robot_status.slaveReady.size(); i++) {
        status.slaveReady.push_back(robot_status.slaveReady[i]);
    }
    for (unsigned int i = 0; i < robot_status.jointExpectPosition.size(); i++) {
        status.jointExpectPosition.push_back(robot_status.jointExpectPosition[i]);
    }
    for (unsigned int i = 0; i < robot_status.jointExpectVelocity.size(); i++) {
        status.jointExpectVelocity.push_back(robot_status.jointExpectVelocity[i]);
    }
    for (unsigned int i = 0; i < robot_status.jointExpectAccelera.size(); i++) {
        status.jointExpectAccelera.push_back(robot_status.jointExpectAccelera[i]);
    }
    for (unsigned int i = 0; i < robot_status.jointActualPosition.size(); i++) {
        status.jointActualPosition.push_back(robot_status.jointActualPosition[i]);
    }
    for (unsigned int i = 0; i < robot_status.jointActualVelocity.size(); i++) {
        status.jointActualVelocity.push_back(robot_status.jointActualVelocity[i]);
    }

    for (unsigned int i = 0; i < robot_status.jointActualCurrent.size(); i++) {
        status.jointActualCurrent.push_back(robot_status.jointActualCurrent[i]);
    }

    for (unsigned int i = 0; i < robot_status.jointActualAccelera.size(); i++) {
        status.jointActualAccelera.push_back(robot_status.jointActualAccelera[i]);
    }

    for (unsigned int i = 0; i < robot_status.jointTemperature.size(); i++) {
        status.jointTemperature.push_back(robot_status.jointTemperature[i]);
    }

    for (unsigned int i = 0; i < robot_status.driverTemperature.size(); i++) {
        status.driverTemperature.push_back(robot_status.driverTemperature[i]);
    }

    for (unsigned int i = 0; i < robot_status.cartActualAccelera.size(); i++) {
        status.cartActualAccelera.push_back(robot_status.cartActualAccelera[i]);
    }

    for (unsigned int i = 0; i < robot_status.cartActualPosition.size(); i++) {
        status.cartActualPosition.push_back(robot_status.cartActualPosition[i]);
    }

    for (unsigned int i = 0; i < robot_status.cartActualVelocity.size(); i++) {
        status.cartActualVelocity.push_back(robot_status.cartActualVelocity[i]);
    }

    for (unsigned int i = 0; i < robot_status.cartExpectAccelera.size(); i++) {
        status.cartExpectAccelera.push_back(robot_status.cartExpectAccelera[i]);
    }

    for (unsigned int i = 0; i < robot_status.cartExpectPosition.size(); i++) {
        status.cartExpectPosition.push_back(robot_status.cartExpectPosition[i]);
    }

    for (unsigned int i = 0; i < robot_status.cartExpectVelocity.size(); i++) {
        status.cartExpectVelocity.push_back(robot_status.cartExpectVelocity[i]);
    }

    for (unsigned int i = 0; i < robot_status.jointAuxiliaryPosition.size(); i++) {
        status.jointAuxiliaryPosition.push_back(robot_status.jointAuxiliaryPosition[i]);
    }

    for (unsigned int i = 0; i < robot_status.jointDynamicTorque.size(); i++) {
        status.jointDynamicTorque.push_back(robot_status.jointDynamicTorque[i]);
    }

    for (unsigned int i = 0; i < robot_status.jointGravityTorque.size(); i++) {
        status.jointGravityTorque.push_back(robot_status.jointGravityTorque[i]);
    }

    for (unsigned int i = 0; i < robot_status.jointActualTorque.size(); i++) {
        status.jointActualTorque.push_back(robot_status.jointActualTorque[i]);
    }

    for (unsigned int i = 0; i < robot_status.jointExtraTorque.size(); i++) {
        status.jointExtraTorque.push_back(robot_status.jointExtraTorque[i]);
    }
}

void DucoCobot::getRobotIOStatus(IOStatusList &status)
{
    IOStatus io_status;
    status.toolIOIn.clear();
    status.toolIOOut.clear();
    status.toolButton.clear();
    status.digitalInputs.clear();
    status.digitalOutputs.clear();
    status.analogCurrentOutputs.clear();
    status.analogVoltageOutputs.clear();
    status.analogCurrentInputs.clear();
    status.analogVoltageInputs.clear();
    status.funRegisterInputs.clear();
    status.funRegisterOutputs.clear();
    status.boolRegisterOutputs.clear();
    status.boolRegisterInputs.clear();
    status.wordRegisterOutputs.clear();
    status.wordRegisterInputs.clear();
    status.floatRegisterOutputs.clear();
    status.floatRegisterInputs.clear();
    _robot->getRobotIOStatus(io_status);

    for (unsigned int i = 0; i < io_status.toolIOIn.size(); i++) {
        status.toolIOIn.push_back(io_status.toolIOIn[i]);
        status.toolIOOut.push_back(io_status.toolIOOut[i]);
    }

    for (unsigned int i = 0; i < io_status.toolButton.size(); i++) {
        status.toolButton.push_back(io_status.toolButton[i]);
    }

    for (unsigned int i = 0; i < io_status.digitalInputs.size(); i++) {
        status.digitalInputs.push_back(io_status.digitalInputs[i]);
        status.digitalOutputs.push_back(io_status.digitalOutputs[i]);
    }

    for (unsigned int i = 0; i < io_status.analogCurrentOutputs.size(); i++) {
        status.analogCurrentOutputs.push_back(io_status.analogCurrentOutputs[i]);
        status.analogVoltageOutputs.push_back(io_status.analogVoltageOutputs[i]);
        status.analogCurrentInputs.push_back(io_status.analogCurrentInputs[i]);
        status.analogVoltageInputs.push_back(io_status.analogVoltageInputs[i]);
    }

    for (unsigned int i = 0; i < io_status.funRegisterInputs.size(); i++) {
        status.funRegisterInputs.push_back(io_status.funRegisterInputs[i]);
        status.funRegisterOutputs.push_back(io_status.funRegisterOutputs[i]);
    }

    for (unsigned int i = 0; i < io_status.boolRegisterInputs.size(); i++) {
        status.boolRegisterInputs.push_back(io_status.boolRegisterInputs[i]);
        status.boolRegisterOutputs.push_back(io_status.boolRegisterOutputs[i]);
    }

    for (unsigned int i = 0; i < io_status.wordRegisterInputs.size(); i++) {
        status.wordRegisterInputs.push_back(io_status.wordRegisterInputs[i]);
        status.wordRegisterOutputs.push_back(io_status.wordRegisterOutputs[i]);
    }

    for (unsigned int i = 0; i < io_status.floatRegisterInputs.size(); i++) {
        status.floatRegisterInputs.push_back(io_status.floatRegisterInputs[i]);
        status.floatRegisterOutputs.push_back(io_status.floatRegisterOutputs[i]);
    }
}

void DucoCobot::get_tcp_pose_command_coord(std::vector<double> &_return, const std::string &tool, const std::string &wobj)
{
    _return.clear();
    _robot->get_tcp_pose_command_coord(_return, tool, wobj);
}

void DucoCobot::get_tcp_speed_command_coord(std::vector<double> &_return, const std::string &tool, const std::string &wobj)
{
    _return.clear();
    _robot->get_tcp_speed_command_coord(_return, tool, wobj);
}

void DucoCobot::get_tcp_acceleration_command_coord(std::vector<double> &_return, const std::string &tool, const std::string &wobj)
{
    _return.clear();
    _robot->get_tcp_acceleration_command_coord(_return, tool, wobj);
}

void DucoCobot::get_tcp_pose_coord(std::vector<double> &_return, const std::string &tool, const std::string &wobj)
{
    _return.clear();
    _robot->get_tcp_pose_coord(_return, tool, wobj);
}

void DucoCobot::get_tcp_speed_coord(std::vector<double> &_return, const std::string &tool, const std::string &wobj)
{
    _return.clear();
    _robot->get_tcp_speed_coord(_return, tool, wobj);
}

void DucoCobot::get_tcp_acceleration_coord(std::vector<double> &_return, const std::string &tool, const std::string &wobj)
{
    _return.clear();
    _robot->get_tcp_acceleration_coord(_return, tool, wobj);
}

void DucoCobot::get_tcp_force_tool(std::vector<double> &_return, const std::string &tool)
{
    _robot->get_tcp_force_tool(_return, tool);
}

int32_t DucoCobot::set_servo_config(int32_t axis_num, int32_t id, int32_t value, int32_t qfmt, bool block)
{
    return _robot->set_servo_config(axis_num, id, value, qfmt, block);
}

int32_t DucoCobot::apply_servo_config(int32_t axis_num, bool block)
{
    return _robot->apply_servo_config(axis_num, block);
}

void DucoCobot::get_motor_pole_pair_number(std::vector<int16_t> &_return)
{
    _robot->get_motor_pole_pair_number(_return);
}

void DucoCobot::get_motor_stator_slots(std::vector<int16_t> &_return)
{
    _robot->get_motor_stator_slots(_return);
}

void DucoCobot::get_axis_ratio(std::vector<int16_t> &_return)
{
    _robot->get_axis_ratio(_return);
}

int32_t DucoCobot::collision_detection_reset()
{
    return _robot->collision_detection_reset();
}

int32_t DucoCobot::set_servo_file_params(int32_t axis_num, int32_t id, const std::string &name, double value, double qfmt)
{
    return _robot->set_servo_file_params(axis_num, id, name, value, qfmt);
}
int32_t DucoCobot::move_jog(const MoveJogTaskParams &param, bool block)
{
    MoveJogTaskParam jog_param;
    jog_param.jog_direction = param.jog_direction;
    jog_param.jog_type = param.jog_type;
    jog_param.axis_num = param.axis_num;
    jog_param.vel = param.vel;
    jog_param.jog_coordinate = param.jog_coordinate;
    jog_param.use_step = param.use_step;
    jog_param.step_cartvalue = param.step_cartvalue;
    jog_param.step_jointValue = param.step_jointValue;
    return _robot->move_jog(jog_param, block);
}

int32_t DucoCobot::stop_manual_move(bool block)
{
    return _robot->stop_manual_move(block);
}

void DucoCobot::get_robot_version(std::string &_return)
{
    _robot->get_robot_version(_return);
}

int32_t DucoCobot::set_teach_pendant(bool enable)
{
    return _robot->set_teach_pendant(enable);
}

int32_t DucoCobot::get_teach_speed()
{
    return _robot->get_teach_speed();
}

int32_t DucoCobot::get_global_speed()
{
    return _robot->get_global_speed();
}

int32_t DucoCobot::set_teach_speed(int32_t v)
{
    return _robot->set_teach_speed(v);
}

int32_t DucoCobot::combine_motion_config(int32_t type, int32_t ref_plane, double fq, double amp, double el_offset, double az_offset, double up_height, const std::vector<int32_t> &time, bool path_dwell, double pendulum_height, const std::vector<OP> &op_list)
{
    std::vector<Op> op_tg;
    for (unsigned int i = 0; i < op_list.size(); i++) {
        Op op_ = change_param(op_list[i]);
        op_tg.push_back(op_);
    }

    return _robot->combine_motion_config(type, ref_plane, fq, amp, el_offset, az_offset, up_height, time, path_dwell, pendulum_height, op_tg);
}

int32_t DucoCobot::enable_combine_motion()
{
    return _robot->enable_combine_motion();
}

int32_t DucoCobot::disable_combine_motion()
{
    return _robot->disable_combine_motion();
}

int32_t DucoCobot::enable_singularity_control()
{
    return _robot->enable_singularity_control();
}

int32_t DucoCobot::disable_singularity_control()
{
    return _robot->disable_singularity_control();
}

int32_t DucoCobot::enable_vibration_control()
{
    return _robot->enable_vibration_control();
}

int32_t DucoCobot::disable_vibration_control()
{
    return _robot->disable_vibration_control();
}

int32_t DucoCobot::move_eaxis(std::vector<std::string> & scheme_name, const std::vector<std::vector<double> > & epose, const std::vector<double> & v, bool block, const OP &op)
{
    Op op_ = change_param(op);
    return _robot->move_eaxis(scheme_name, epose, v, block, op_);
}

int32_t DucoCobot::movej2_eaxis(const std::vector<double> &joints_list, double v, double a, double rad, std::vector<std::string> & scheme_name, const std::vector<std::vector<double> > & epose, const std::vector<double> & eaxis_v, bool block, const OP &op, bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->movej2_eaxis(joints_list, v, a, rad, scheme_name, epose, eaxis_v, block, op_, def_acc);
}

int32_t DucoCobot::movej2_pose_eaxis(const std::vector<double> &p, double v, double a, double rad, const std::vector<double> &qnear, const std::string &tool, const std::string &wobj, std::vector<std::string> & scheme_name, const std::vector<std::vector<double> > & epose, const std::vector<double> & eaxis_v, bool block, const OP &op, bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->movej2_pose_eaxis(p, v, a, rad, qnear, tool, wobj, scheme_name, epose, eaxis_v, block, op_, def_acc);
}

int32_t DucoCobot::movel_eaxis(const std::vector<double> &p, double v, double a, double rad, const std::vector<double> &qnear, const std::string &tool, const std::string &wobj, std::vector<std::string> & scheme_name, const std::vector<std::vector<double> > & epose, const std::vector<double> & eaxis_v, bool block, const OP &op, bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->movel_eaxis(p, v, a, rad, qnear, tool, wobj, scheme_name, epose, eaxis_v, block, op_, def_acc);
}

int32_t DucoCobot::move_circle_eaxis(const std::vector<double> &p1, const std::vector<double> &p2, double v, double a, double rad, int32_t mode, const std::vector<double> &qnear, const std::string &tool, const std::string &wobj, std::vector<std::string> & scheme_name, const std::vector<std::vector<double> > & epose, const std::vector<double> & eaxis_v, bool block, const OP &op, bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->move_circle_eaxis(p1, p2, v, a, rad, mode, qnear, tool, wobj, scheme_name, epose, eaxis_v, block, op_, def_acc);
}

int32_t DucoCobot::servol_eaxis(const std::vector<double> &pose_list, double v, double a, const std::vector<double> &q_near, const std::string &tool, const std::string &wobj, const std::vector<std::string> &scheme_name, const std::vector<std::vector<double> > &epose, const std::vector<double> &eaxis_v, bool block, double kp, const double kd, double smooth_vel, double smooth_acc)
{
    return _robot->servol_eaxis(pose_list, v, a, q_near, tool, wobj, scheme_name, epose, eaxis_v, block, kp, kd, smooth_vel, smooth_acc);
}

int32_t DucoCobot::movec_eaxis(const std::vector<double> &p1, const std::vector<double> &p2, double v, double a, double rad, const std::vector<double> &qnear, const std::string &tool, const std::string &wobj, std::vector<std::string> & scheme_name, const std::vector<std::vector<double> > & epose, const std::vector<double> & eaxis_v, bool block, const OP &op, bool def_acc, int32_t mode, double arc_rad)
{
    Op op_ = change_param(op);
    return _robot->movec_eaxis(p1, p2, v, a, rad, qnear, tool, wobj, scheme_name, epose, eaxis_v, block, op_, def_acc, mode, arc_rad);
}

ReachabilityParams DucoCobot::reach_check( const std::vector<double> &base, const std::vector<double> &tool, const std::vector<double> &wobj, const std::vector<double> &ref_pos, const std::vector<std::vector<double> > &check_points)
{
    ReachabilityParam check_result;
    _robot->reach_check(check_result, base, tool, wobj, ref_pos, check_points);
    ReachabilityParams rlt = {check_result.result,check_result.index, check_result.singularity_type};
    return rlt;
}

int32_t DucoCobot::move_jog_eaxis(const std::string &name, int32_t direction, double vel, bool block)
{
    return _robot->move_jog_eaxis(name, direction, vel, block);
}

void DucoCobot::get_eaxis_info(std::vector<EAxisInfo> &info)
{
    info.clear();
    std::vector<EAxissInfo> new_info;
    _robot->get_eaxis_info(new_info);
    for(unsigned int i = 0; i < new_info.size(); i++){
        EAxisInfo temp;
        temp.scheme_name = new_info[i].index;
        temp.status = new_info[i].status;
        temp.pos = new_info[i].pos;
        temp.vel = new_info[i].vel;
        temp.acc = new_info[i].acc;
        info.push_back(temp);
    }
    return;
}

int32_t DucoCobot::enable_eaxis_scheme(const std::string& scheme_name)
{
    return _robot->enable_eaxis_scheme(scheme_name);
}

int32_t DucoCobot::disable_eaxis_scheme(const std::string& scheme_name)
{
    return _robot->disable_eaxis_scheme(scheme_name);
}

int32_t DucoCobot::set_hand_teach_parameter(const int32_t space, const std::vector<int32_t> joint_scale, const std::vector<int32_t> cart_scale, const int32_t coord_type, const std::vector<bool> &direction, const int32_t global_scale)
{
    return _robot->set_hand_teach_parameter(space, joint_scale, cart_scale, coord_type, direction, global_scale);
}

int32_t DucoCobot::set_pendant_type(const int32_t type)
{
    return _robot->set_pendant_type(type);
}

int32_t DucoCobot::set_blend_ahead(const int32_t per, int num)
{
    return _robot->set_blend_ahead(per, num);
}

int32_t DucoCobot::start_realtime_mode(int32_t mode, double filter_bandwidth, double com_lost_time)
{
    return _robot->start_realtime_mode(mode, filter_bandwidth, com_lost_time);
}

int32_t DucoCobot::end_realtime_mode()
{
    return _robot->end_realtime_mode();
}

int32_t DucoCobot::realtime_data_enqueue(const std::vector<RealTimeData> &realtime_data, bool block)
{
    std::vector<RealTimeControlData> realtime_data_tmp;
    if(realtime_data.size() == 0)
        return 4;
    for (unsigned int i = 0; i < realtime_data.size(); ++i) {
        RealTimeControlData real_data;

        for (unsigned int j = 0; j < realtime_data[i].joint_pos_cmd.size(); ++j) {
            real_data.joint_pos_cmd.push_back(realtime_data[i].joint_pos_cmd[j]);
        }
        for (unsigned int j = 0; j < realtime_data[i].joint_vel_cmd.size(); ++j) {
            real_data.joint_vel_cmd.push_back(realtime_data[i].joint_vel_cmd[j]);
        }
        for (unsigned int j = 0; j < realtime_data[i].joint_torq_cmd.size(); ++j) {
            real_data.joint_torq_cmd.push_back(realtime_data[i].joint_torq_cmd[j]);
        }
        for (unsigned int k = 0; k < realtime_data[i].cart_pos_tool_wobj_cmd.size(); ++k) {
            real_data.cart_pos_tool_wobj_cmd.push_back(realtime_data[i].cart_pos_tool_wobj_cmd[k]);
        }
        for (unsigned int k = 0; k < realtime_data[i].cart_vel_tool_wobj_cmd.size(); ++k) {
            real_data.cart_vel_tool_wobj_cmd.push_back(realtime_data[i].cart_vel_tool_wobj_cmd[k]);
        }
        for (unsigned int k = 0; k < realtime_data[i].cart_ft_cmd.size(); ++k) {
            real_data.cart_ft_cmd.push_back(realtime_data[i].cart_ft_cmd[k]);
        }

        real_data.status = realtime_data[i].status;
        realtime_data_tmp.push_back(real_data);
    }

    return _robot->realtime_data_enqueue(realtime_data_tmp, block);
}

int32_t DucoCobot::clear_realtime_data_queue()
{
    return _robot->clear_realtime_data_queue();
}

int32_t DucoCobot::get_realtime_data_queue_size()
{
    return _robot->get_realtime_data_queue_size();
}

int32_t DucoCobot::spline_op(const std::vector<PointOP> &pose_list, double v, double a, const std::string &tool, const std::string &wobj, bool block, const OP &op, double r, bool def_acc)
{
    std::vector<PointOp> points;
    for (unsigned int i = 0; i < pose_list.size(); i++) {
        PointOp pp;
        pp.pos = pose_list[i].pos;
        pp.op = change_param(pose_list[i].op);
        points.push_back(pp);
    }
    Op op_ = change_param(op);
    return _robot->spline_op(points, v, a, tool, wobj, block, op_, r, def_acc);
}

int32_t DucoCobot::trackEnqueueOp(const std::vector<PointOP> &track, bool block)
{
    std::vector<PointOp> points;
    for (unsigned int i = 0; i < track.size(); i++) {
        PointOp pp;
        pp.pos = track[i].pos;
        pp.op = change_param(track[i].op);
        points.push_back(pp);
    }
    return _robot->trackEnqueueOp(points, block);
}

int32_t DucoCobot::switch_mode(const int32_t mode)
{
    return _robot->switch_mode(mode);
}

int64_t DucoCobot::read_encoder_count()
{
    return _robot->read_encoder_count();
}

void DucoCobot::get_origin_DH(std::vector<std::vector<double> > &dh)
{
    return _robot->get_origin_DH(dh);
}

void DucoCobot::get_calib_DH(std::vector<std::vector<double> > &calib_dh)
{
    return _robot->get_calib_DH(calib_dh);
}

void DucoCobot::get_robot_type(std::vector<std::string> &type)
{
    _robot->get_robot_type(type);
}

void DucoCobot::get_ext_torque(std::vector<double> &torque)
{
    _robot->get_ext_torque(torque);
}

int32_t DucoCobot::set_kinematic_calibration_params(const std::vector<std::vector<double> > &params)
{
    return _robot->set_kinematic_calibration_params(params);
}

void DucoCobot::get_pos_bias(std::vector<double> &bias)
{
    _robot->get_pos_bias(bias);
}

void DucoCobot::get_system_value_lists(std::vector<std::vector<double> > &value, const std::string &name)
{
    _robot->get_system_value_lists(value, name);
}

int32_t DucoCobot::set_dynamic_calibration_params(const std::vector<std::vector<double> > &params)
{
    return _robot->set_dynamic_calibration_params(params);
}

void DucoCobot::get_dynamic_calibration_params(std::vector<std::vector<double> > &params)
{
    _robot->get_dynamic_calibration_params(params);
}

int32_t DucoCobot::upload_robot_param_to_toolboard(const std::string &passwd)
{
    return _robot->upload_robot_param_to_toolboard(passwd);
}

int32_t DucoCobot::set_kinematic_calibration_info(const std::string &passwd, const std::string& version)
{
    return _robot->set_kinematic_calibration_info(passwd, version);
}

int32_t DucoCobot::set_dynamic_calibration_info(const std::string &passwd, const std::string& version)
{
    return _robot->set_dynamic_calibration_info(passwd, version);
}

int32_t DucoCobot::set_vibration_calibration_info(const std::string &passwd, const std::string& version)
{
    return _robot->set_vibration_calibration_info(passwd, version);
}

void DucoCobot::get_axis_motor_rated_current(std::vector<double> &rated)
{
    _robot->get_axis_motor_rated_current(rated);
}

void DucoCobot::get_axis_motor_kt(std::vector<double> &kt)
{
    _robot->get_axis_motor_kt(kt);
}

int32_t DucoCobot::abort(const bool block)
{
    return _robot->abort(block);
}

void DucoCobot::get_vibration_calibration_params(std::vector<std::vector<double> > &params)
{
    _robot->get_vibration_calibration_params(params);
}

int32_t DucoCobot::save_kinematic_calibration_params(const std::string &passwd)
{
    return _robot->save_kinematic_calibration_params(passwd);
}

int32_t DucoCobot::save_dynamic_calibration_params(const std::string &passwd)
{
    return _robot->save_dynamic_calibration_params(passwd);
}

void DucoCobot::clear_error_message()
{
    _robot->clear_error_message();
}

int64_t DucoCobot::cal_traj_time(const TrajTimeParams& param)
{
    TrajTimeParam traj_param;
    traj_param.type = param.type;
    traj_param.vel = param.vel;
    traj_param.acc = param.acc;
    traj_param.tool = param.tool;
    traj_param.wobj = param.wobj;
    traj_param.circle = param.circle;
    traj_param.scale = param.scale;
    traj_param.start = param.start;
    traj_param.target = param.target;
    traj_param.middle = param.middle;
    traj_param.qnear = param.qnear;
    return _robot->cal_traj_time(traj_param);
}

int64_t DucoCobot::get_hardware_clock()
{
    return _robot->get_hardware_clock();
}

void DucoCobot::get_tool_data(std::vector<double> & tool, const std::string& name)
{
    return _robot->get_tool_data(tool, name);
}

void DucoCobot::get_tool_load(std::vector<double> & load, const std::string& name)
{
    return _robot->get_tool_load(load, name);
}

void DucoCobot::get_wobj(std::vector<double> & wobj, const std::string& name)
{
    return _robot->get_wobj(wobj, name);
}

void DucoCobot::get_base(std::vector<double> & base)
{
    _robot->get_base(base);
}

void DucoCobot::get_home_pose(std::vector<double> & pose)
{
    _robot->get_home_pose(pose);
}

int32_t DucoCobot::set_tool_data_workcell(const std::string& name, const std::vector<double> & tool, const std::vector<double> & payload, const std::vector<double> & inertia_tensor)
{
    return _robot->set_tool_data_workcell(name, tool, payload, inertia_tensor);
}

int32_t DucoCobot::set_wobj_workcell(const std::string &name, const std::vector<double> &wobj)
{
    return _robot->set_wobj_workcell(name, wobj);
}

int32_t DucoCobot::move_fixed(const std::string &tool, const std::string &wobj, const int32_t axis, const int32_t time, std::vector<std::string> & scheme_name, const std::vector<std::vector<double> > & epose, const std::vector<double> & eaxis_v, const bool block, const OP &op, const bool def_acc)
{
    Op op_ = change_param(op);
    return _robot->move_fixed(tool, wobj, axis, time, scheme_name, epose, eaxis_v, block, op_, def_acc);
}

int32_t DucoCobot::track_enqueue_op_vel(const std::vector<PointOP> &track, const bool block)
{
    std::vector<PointOp> points;
    for (unsigned int i = 0; i < track.size(); i++) {
        PointOp pp;
        pp.pos = track[i].pos;
        pp.op = change_param(track[i].op);
        pp.__set_vel(track[i].vel);
        pp.__set_blend_time(track[i].blend_time);
        pp.__set_dwell_time(track[i].dwell_time);
        points.push_back(pp);
    }

    return _robot->track_enqueue_op_vel(points, block);
}

int32_t DucoCobot::track_cart_vel_motion(const double acc, const std::string &tool, const std::string &wobj, const bool block)
{
    return _robot->track_cart_vel_motion(acc, tool, wobj, block);
}

PathOffsetResult DucoCobot::path_offset_cal(const int32_t path_type, const std::vector<std::vector<double> > &path_point, const std::string &tool, const std::string &wobj, const std::vector<double> &path_offset, const std::vector<double> &path_retract, const std::vector<double> &tool_rotation, const double path_rotation, const std::vector<double> &weld_rotation, const int32_t tool_z_offset, const std::vector<int32_t> &path_type_list, const std::vector<double> &plane_normals, bool average_height)
{
    ::PathOffsetResult tmp;
    _robot->path_offset_cal(tmp, path_type, path_point, tool, wobj, path_offset, path_retract, tool_rotation, path_rotation, weld_rotation, tool_z_offset, path_type_list, plane_normals, average_height);
    PathOffsetResult rlt;
    rlt.path_result = tmp.path_result;
    rlt.status_code = tmp.status_code;
    return rlt;
}

int32_t DucoCobot::set_installation(const std::vector<double> &installation)
{
    return _robot->set_installation(installation);
}

std::vector<double> DucoCobot::get_installation()
{
    std::vector<double> rlt;
    _robot->get_installation(rlt);
    return rlt;
}

int32_t DucoCobot::enable_laser_track()
{
    return _robot->enable_laser_track();
}

int32_t DucoCobot::set_laser_track_params(const int32_t plane, const int32_t freq, const int32_t lead_len, const std::vector<double> &active, const std::vector<double> &kp, const std::vector<double> &kd, const std::vector<double> &offset, const std::vector<double> &offset_vel, const std::vector<double> &filter_coe, const bool path_length_correction, const bool track_type)
{
    return _robot->set_laser_track_params(plane, freq, lead_len, active, kp, kd, offset, offset_vel, filter_coe, path_length_correction, track_type);
}

int32_t DucoCobot::disable_laser_track()
{
    return _robot->disable_laser_track();
}

int32_t DucoCobot::reset_laser_track()
{
    return _robot->reset_laser_track();
}

int32_t DucoCobot::write_laser_search_pos(const std::vector<double> &pos)
{
    return _robot->write_laser_search_pos(pos);
}

int32_t DucoCobot::set_arc_system_params(double coeff_K, int32_t lag_time, int32_t start_time, const std::vector<double> &sensi_coeff, double diff_constant, double diff_value, bool voltage_track, bool cal_lag_time, bool arc_direction, int32_t ref_cycle_times)
{
    return _robot->set_arc_system_params(coeff_K, lag_time, start_time, sensi_coeff, diff_constant, diff_value, voltage_track, cal_lag_time, arc_direction, ref_cycle_times);
}

int32_t DucoCobot::set_arc_track_params(int32_t freq, const std::vector<bool> &active, const std::vector<double> &kp, const std::vector<double> &kd, const std::vector<double> &max_displacement, const std::vector<double> &max_displacement_vel, double base_current, bool track_type, const std::vector<double> &max_displacement_cycle, double constant_bias)
{
    return _robot->set_arc_track_params(freq, active, kp, kd, max_displacement, max_displacement_vel, base_current, track_type, max_displacement_cycle,constant_bias);
}

int32_t DucoCobot::enable_arc_track(bool block)
{
    return _robot->enable_arc_track(block);
}

int32_t DucoCobot::disable_arc_track(bool block)
{
    return _robot->disable_arc_track(block);
}

std::vector<int32_t> DucoCobot::get_arc_track_lag_time()
{
    std::vector<int32_t> result;
    _robot->get_arc_track_lag_time(result);
    return result;
}

int32_t DucoCobot::reset_arc_track()
{
    return _robot->reset_arc_track();
}

int32_t DucoCobot::write_arc_current_data(double current)
{
    return _robot->write_arc_current_data(current);
}

int32_t DucoCobot::clear_arc_current_data()
{
    return _robot->clear_arc_current_data();
}

std::vector<double> DucoCobot::start_load_identification()
{
    std::vector<double> data;
    _robot->start_load_identification(data);
    return data;
}

std::vector<std::vector<double> > DucoCobot::get_eaxis_coord(const std::vector<std::string> &eaxis_scheme_name)
{
    std::vector<std::vector<double> > result;
    _robot->get_eaxis_coord(result, eaxis_scheme_name);
    return result;
}

int32_t DucoCobot::set_eaxis_coord(const std::vector<std::string> &eaxis_scheme_name, const std::vector<std::vector<double> > &coord_list)
{
    return _robot->set_eaxis_coord(eaxis_scheme_name, coord_list);
}

int32_t DucoCobot::set_remote_tool_data(const std::string &name, const std::vector<double> &tool_offset, const std::vector<double> &payload, const std::vector<double> &inertia_tensor)
{
    return _robot->set_remote_tool_data(name, tool_offset, payload, inertia_tensor);
}

int32_t DucoCobot::set_remote_tool_data_workcell(const std::string &name, const std::vector<double> &tool_offset, const std::vector<double> &payload, const std::vector<double> &inertia_tensor)
{
    return _robot->set_remote_tool_data_workcell(name, tool_offset, payload, inertia_tensor);
}

int32_t DucoCobot::write_ecslave_pdo(const std::string &name, const int32_t value)
{
    return _robot->write_ecslave_pdo(name, value);
}

int32_t DucoCobot::read_ecslave_pdo(const std::string &name, int32_t &value)
{
    ReadPDOResult tmp;
    _robot->read_ecslave_pdo(tmp, name);
    value = tmp.pdo_result;
    return tmp.fun_result;
}

int32_t DucoCobot::add_path_points(const std::vector<PathPoint> &points)
{
    s_path_points_mutex.lock();
    for (unsigned int i = 0; i < points.size(); i++)
    {
        if(points[i].point.size() < 6 || points[i].type < 0 || points[i].type > 1
                || points[i].vel < 0 || points[i].acc < 0 || points[i].rad < 0)
        {
            s_path_points_mutex.unlock();
            return TaskState::ST_ParameterMismatch;
        }

        _path_points_internal.push_back(points[i]);
    }

    s_path_points_mutex.unlock();
    return TaskState::ST_Finished;
}

int32_t DucoCobot::start_move_by_path()
{
    if(_path_points_internal.size() == 0)
        return TaskState::ST_ParameterMismatch;

    _stop_move_by_path_flag = false;
    int32_t id_or_rlt = TaskState::ST_Finished;
    for (; 0 < _path_points_internal.size();)
    {
        if(_stop_move_by_path_flag)
            return TaskState::ST_Stopped;

        s_path_points_mutex.lock();
        PathPoint point = _path_points_internal.front();
        _path_points_internal.erase(_path_points_internal.begin());
        s_path_points_mutex.unlock();
        if(point.type == 0)
        {
            id_or_rlt = movej2(point.point, point.vel, point.acc, point.rad, true);
            if(id_or_rlt != TaskState::ST_Finished && !(point.rad > 0 && id_or_rlt == TaskState::ST_Interrupt))
                return id_or_rlt;
        }
        else if (point.type == 1)
        {
            id_or_rlt = movel(point.point, point.vel, point.acc, point.rad, std::vector<double>{}, point.tool, point.wobj, true);
            if(id_or_rlt != TaskState::ST_Finished && !(point.rad > 0 && id_or_rlt == TaskState::ST_Interrupt))
                return id_or_rlt;
        }

        if(point.rad > 0)
            continue;

#ifdef WIN32
        thrift_usleep(100000);
#else
        usleep(100000);
#endif
    }

    return TaskState::ST_Finished;
}

int32_t DucoCobot::stop_move_by_path()
{
    _stop_move_by_path_flag = true;
    return stop(true);
}

int32_t DucoCobot::clear_path()
{
    s_path_points_mutex.lock();
    _path_points_internal.clear();
    s_path_points_mutex.unlock();
    return TaskState::ST_Finished;
}

int32_t DucoCobot::get_path_points_size()
{
    return _path_points_internal.size();
}



}




