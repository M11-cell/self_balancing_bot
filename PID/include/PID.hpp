#ifndef PID_HPP
#define PID_HPP

#include <cmath> 
#include <limits> 
#include <chrono>
#include <utility>

class PID{

    public: 

        PID(
            double p = 0.0,
            double i = 0.0,
            double d = 0.0,
            double setpoint = 0.0,
            std::pair<double, double> output_limits = {-std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity()},
            std::pair<double, double> integral_limits = {-std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity()}
        ); 

        ~PID();         
        
        //returns output 
        double update(double current_value);
    
        //resets pid to 0
        void reset(); 

        //tunes pid 
        void tune(double p, double i, double d); 

        //configures new setpoint
        void set_setpoint(double new_setpoint); 

        double kp; 
        double kd; 
        double ki; 
        double setpoint_; 
        std::pair<double, double> output_limits; 
        std::pair<double, double> integral_limits; 
        double output; 

    private: 

        double proportional_{0.0}; 
        double derivative_{0.0}; 
        double integral_{0.0};

        std::chrono::time_point<std::chrono::steady_clock> last_time_;
        double last_error = 0.0; 
        bool first_update = true; 
};

#endif //PID_HPP