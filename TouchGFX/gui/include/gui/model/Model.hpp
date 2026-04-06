#ifndef MODEL_HPP
#define MODEL_HPP

class ModelListener;

class Model
{
public:
    Model();

    void bind(ModelListener* listener)
    {
        modelListener = listener;
    }

    void tick();

    void btn_ledClicked();
    
    void btn_beepTouch();
    void btn_beepClicked();
    
    
protected:
    ModelListener* modelListener;
};

#endif // MODEL_HPP
