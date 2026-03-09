#include"rclcpp/rclcpp.hpp"
#include"chrono"
#include"geometry_msgs/msg/twist.hpp"
#include"turtlesim/msg/pose.hpp"
using namespace std::chrono_literals;
class turtle_control:public rclcpp::Node
{
    private:
        rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr subscriber_;//之所以不用make_shared，是因为rclcpp已经在创建publisher时帮你做过这事了
        rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
        double target_x{1.0};
        double target_y{1.0};
        double lambda_{1.0};//比例系数，防止速度过小
        double max_speed{1.0};//防止速度过大

    public:
        explicit turtle_control(const std::string& name):Node(name)
        {
            subscriber_=this->create_subscription<turtlesim::msg::Pose>("/turtle1/pose",10,std::bind(&turtle_control::call_back_func,this,std::placeholders::_1));
            publisher_=this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel",10);
           
        }
        void call_back_func(const turtlesim::msg::Pose::SharedPtr pose)
        {
            //获取当前位置
            auto current_x=pose->x;
            auto current_y=pose->y;
            RCLCPP_INFO(get_logger(),"当前位置x=%f,y=%f",current_x,current_y);
            //计算距离差和角度差
            auto distance=std::sqrt((target_x-current_x)*(target_x-current_x)+(target_y-current_y)*(target_y-current_y));
            auto angle=std::atan2((target_y-current_y),(target_x-current_x))-pose->theta;
            //控制策略
            auto msg=geometry_msgs::msg::Twist();
            if (distance >0.1)
            {
                if(fabs(angle)>0.2)
                {
                    msg.angular.z=fabs(angle);
                }
                else
                {
                     msg.linear.x=distance*lambda_;
                     //限制速度
                    if (msg.linear.x>max_speed)
                    {
                        msg.linear.x=max_speed;
                    }
                  
                }
            }
            publisher_->publish(msg);

        }
       
};
int main(int argc,char** argv)
{
    rclcpp::init(argc,argv);
    auto node =std::make_shared<turtle_control>("node_ctrl");//实例化的时候用make_shared有利于节省开销
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}