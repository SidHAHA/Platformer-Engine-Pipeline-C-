# include "animator.h"

# include "entities/entity.h"

void Animator::update()
{
    // updating present animation sprite
    sprite.changeTo(animations[currAnim].frames.get(frame));

    timer++;
    
    if(timer >= animations[currAnim].timePerFrame)
    {
        frame++;
        timer %= 1;
    }

    if(frame >= animations[currAnim].frames.getSize())
    {
        frame = 0;
        // TODO: add optional loopable
    }
}

void Animator::render()
{
    // sprite.draw(m_entity->position + Vector2(0, -UNIT_SIZE)); // TEMP
    sprite.draw(m_entity->position);
}

void Animator::createAnimation(std::string name, int timePerFrame)
{
    Animation anim;
    anim.name = name;
    anim.timePerFrame = timePerFrame;

    animations[name] = anim; // !! not dead memory. unordered_list COPIES the anim :>
}

void Animator::addFrame(std::string animName, Sprite frame)
{
    if(!animations.contains(animName))
    {
        std::cout <<
        "ANIMATOR PROBLEM: NO SUCH ANIMATION CALLED \""
            << animName << "\". \n FRAME NOT ADDED.";
        
            return;
    }

    animations[animName].frames.add(frame);
}

void Animator::setAnimation(std::string animName)
{
    if(currAnim == animName)
        return;

    currAnim = animName;
    
    frame = 0;
    timer = 0;
}

void Animator::updateXDir(int dir)
{
    xDir = dir;

    sprite.xFlip = xDir != xDefaultDir;
}