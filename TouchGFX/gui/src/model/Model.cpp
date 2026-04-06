#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>

#include "device_if.h"

Model::Model()
    : modelListener(0)
{
}

void Model::tick()
{
}

void Model::btn_ledClicked()
{
// #ifndef SIMULATOR
//     printf("btn_led model clicked!\n");
// #endif // !SIMULATOR
}

void Model::btn_beepTouch()
{
    midd_beep_On(); /* 蜂鸣器响 */
}

void Model::btn_beepClicked()
{

    midd_beep_Off(); /* 蜂鸣器停止 */
}
