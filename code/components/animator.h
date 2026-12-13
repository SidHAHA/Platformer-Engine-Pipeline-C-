# ifndef ANIMATOR_H
# define ANIMATOR_H

# include "component.h"
# include "gfx/sprite.h"

# include "utils/list.h"

# include <string>
# include <unordered_map>


struct Animation
{
    std::string name;
    
    List<Sprite> frames;
    
    int timePerFrame;
};


class Animator : public Component
{
private:
    std::unordered_map<std::string, Animation> animations;
    std::string currAnim;

    int frame;
    int timer;

    int xDir = -1, xDefaultDir = -1; // default dir checks if to flip the sprite or not

public:
    Sprite sprite;
    
    void update() override;
    void render() override;

    void createAnimation(std::string name, int ticksPerFrame);
    void addFrame(std::string animName, Sprite frame);

    void setAnimation(std::string animName);

    void updateXDir(int dir);
};

# endif