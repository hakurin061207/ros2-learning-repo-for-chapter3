#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "chrono"
using namespace std::chrono_literals;
class turtle_circle:public rclcpp::Node
{
    private:
        rclcpp::TimerBase::SharedPtr timer_;
        rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
    public:
        explicit turtle_circle(const std::string& name):Node(name)
        {
            publisher_=this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel",10);
            timer_=this->create_timer(1000ms,std::bind(&turtle_circle::call_back_func,this));//为什么要周期回调
        }
        void call_back_func()
        {
            auto msg=geometry_msgs::msg::Twist();//这里就是创建话题？
            msg.linear.x=1.0;
            msg.angular.z=0.5;      
            publisher_->publish(msg);
        }

};
int main(int argc,char** argv)
{
    rclcpp::init(argc,argv);
    auto node =std::make_shared<turtle_circle>("node_cir");
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}