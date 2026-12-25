#include <pid_controller_node.hpp> 


PIDController::PIDController(const rclcpp::NodeOptions& options) : Node("pid_controller_node", options)
{

    //declaring all params here
    this->declare_parameter<std::string>("state_topic", "/state");
    this->declare_parameter<std::string>("setpoint_topic", "/setpoint");
    this->declare_parameter("control_effort_topic", "/control_effort");
    this->declare_parameter("pid_enable_topic", "/pid_enable");
    this->declare_parameter("p_gain", 0.0);
    this->declare_parameter("i_gain", 0.0);
    this->declare_parameter("d_gain", 0.0);
    this->declare_parameter("output_min", 0.0);
    this->declare_parameter("output_max", 0.0);
    this->declare_parameter("integral_min", 0.0);
    this->declare_parameter("integral_max", 0.0);
    this->declare_parameter("reverse_action", false);
    this->declare_parameter("auto_start", true); 

    initConrtoller(); 

    std::string state_topic = this->get_parameter("state_topic").as_string(); 
    std::string setpoint_topic = this->get_parameter("setpoint_topic").as_string(); 
    std::string pid_enable_topic = this->get_parameter("pid_enable_topic").as_string(); 
    std::string control_effort_topic = this->get_parameter("control_effort_topic").as_string(); 

    
    //creating subscriptions 
    control_pub_ = this->create_publisher<std_msgs::msg::Float64>(control_effort_topic, rclcpp::SystemDefaultsQoS()); 
    state_sub_ = this->create_subscription<std_msgs::msg::Float64>(
        state_topic,
        rclcpp::SystemDefaultsQoS(),
        [this](const std_msgs::msg::Float64::UniquePtr& msg){
            return state_callback(msg);
        }
    );
    setpoint_sub_ = this->create_subscription<std_msgs::msg::Float64>(
        setpoint_topic,
        rclcpp::SystemDefaultsQoS(),
        [this](const std_msgs::msg::Float64::UniquePtr& msg){
            return setpoint_callback(msg); 
        }
    );
    pid_enable_sub_ = this->create_subscription<std_msgs::msg::Bool>(
        pid_enable_topic,
        rclcpp::SystemDefaultsQoS(),
        [this](const std_msgs::msg::Bool::UniquePtr& msg){
            return pid_enable_callback(msg); 
        }
    );

    params_callback_handle_ = this->add_on_set_parameters_callback(
        [this](const std::vector<rclcpp::Parameter>& parameters){
            return parameters_callback(parameters);
        }
    );

    auto_mode_ = this->get_parameter("auto_mode").as_bool(); 
    reverse_action_ = this->get_parameter("reverse_action").as_bool(); 

    //rclpp messages saying subscriptions initialized, and what each thing is subscribed to, blah blah blah 

}

void PIDController::initConrtoller(){

    double p_gain = this->get_parameter("p_gain").as_double(); 
    double i_gain = this->get_parameter("i_gain").as_double(); 
    double d_gain = this->get_parameter("d_gain").as_double();

    double output_min =  this->get_parameter("output_min").as_double();
    double output_max =  this->get_parameter("output_max").as_double();

    double integral_min =  this->get_parameter("integral_min").as_double();
    double integral_max =  this->get_parameter("integral_max").as_double();

    pid_config_ = std::make_unique<PID>(p_gain, i_gain, d_gain, 
        std::make_pair(output_min, output_max), std::make_pair(integral_min, integral_max));
     
}