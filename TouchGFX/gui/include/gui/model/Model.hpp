#ifndef MODEL_HPP
#define MODEL_HPP

class ModelListener;

class Model
{
public:
    Model();

    void bind(ModelListener *listener)
    {
        modelListener = listener;
    }

    void tick();

    void btn_beepTouch();   /* 蜂鸣器 打开 */
    void btn_beepClicked(); /* 蜂鸣器 关闭 */

    bool getRtcDataTime(char *str);          /* 获取 RTC 日期时间 */
    bool getRtcDataTime_viewInit(char *str); /* 获取 RTC 日期时间（用于视图初始化） */

protected:
    ModelListener *modelListener;
};

#endif // MODEL_HPP
