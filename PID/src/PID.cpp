#include "PID.hpp"

PID::PID(
    double p, 
    double i, 
    double d, 
    double setpoint_val,
    std::pair<double, double> output_limits_val, 
    std::pair<double, double> integral_limits_val
    ) : kp(p),
        kd(d),
        ki(i),
        setpoint_(setpoint_val),
        output_limits(output_limits_val),
        integral_limits(integral_limits_val)
    {
    }  

double PID::update(double current_val){

    auto current_time = std::chrono::steady_clock::now(); 

    std::chrono::duration<double> time_delta = current_time - last_time_;
    double dt = time_delta.count(); 

    double error = setpoint_ - current_val; 

    if(first_update || last_error < 1e-15){
        first_update = false; 
        last_time_ = current_time; 
        return output; 
    }

    proportional_ = kp * error;

    integral_ += ki* error * dt; 
    integral_ = std::max(std::min(integral_, integral_limits.second), integral_limits.first);

    double error_diff = error - last_error; 
    derivative_ = (kd * error_diff)/dt; 

    output = proportional_ + integral_ + derivative_; 
    output = std::max(std::min(output, output_limits.second), output_limits.first);

    last_error = error; 
    last_time_ = current_time; 

    return output; 
}


void PID::reset(){

    integral_ = 0.0; 
    last_error = 0.0; 
    first_update = true;
    output = 0.0; 
    last_time_ = std::chrono::steady_clock::now(); 
}

void PID::set_setpoint(double new_setpoint){
    setpoint_ = new_setpoint; 
}
