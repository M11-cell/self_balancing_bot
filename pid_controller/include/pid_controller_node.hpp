#ifndef PID_CONTROLLER_NODE_HPP
#define PID_CONTROLLER_NODE_HPP

#include <memory>
#include <string> 

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float64.hpp>
#include <std_msgs/msg/bool.hpp>
#include <rcl_interfaces/msg/set_parameters_result.hpp>

#include "PID.hpp" 

class PIDController : public rclcpp::Node{

    public: 

        PIDController(const rclcpp::NodeOptions& options); 

        ~PIDController() = default; 

    private: 

        std::unique_ptr<PID> pid_config_; 

        rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr control_pub_; 
        rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr state_sub_; 
        rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr setpoint_sub_; 
        rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr pid_enable_sub_; 

        OnSetParametersCallbackHandle::SharedPtr params_callback_handle_; 
        rcl_interfaces::msg::SetParametersResult parameters_callback(const std::vector<rclcpp::Parameter>& parameters); 

        double current_state{0.0};
        double setpoint{0.0};
        bool has_received_state_{false};
        bool has_received_setpoint_{false};
        bool auto_mode_{true};
        bool reverse_action_{false}; 

        void initConrtoller(); 
        void state_callback(const std_msgs::msg::Float64::UniquePtr& msg);
        void setpoint_callback(const std_msgs::msg::Float64::UniquePtr& msg); 
        void pid_enable_callback(const std_msgs::msg::Bool::UniquePtr& msg);

};


#endif //PID_CONTROLLER_NODE_HPP