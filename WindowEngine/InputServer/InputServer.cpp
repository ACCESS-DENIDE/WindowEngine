#include "InputServer.hpp"

ACD::InputType ACD::InputServer::CheckInput(InputEvent &event)
{
    return InputType();
}

ACD::InputServer::InputServer()
{
    io=nullptr;
    is_ready=false;
    groups_amount=0;
    groups=nullptr;
}

ACD::InputServer::InputServer(ImGuiIO *new_io)
{
    io=new_io;
    is_ready=true;
    groups_amount=0;
    groups=nullptr;
}

ACD::InputServer::InputServer(const InputServer &origin)
{
    this->io=origin.io;
    this->is_ready=origin.is_ready;
    this->last_mouse_pos=origin.last_mouse_pos;
    this->active_group=origin.active_group;
    this->groups_amount=origin.groups_amount;

    this->groups=new InputGroup[groups_amount];
    for(int i=0; i<groups_amount; i++){
        this->groups[i]=origin.groups[i];
    }

}

void ACD::InputServer::PollInputs()
{
    if(is_ready==false){
        s_log.Log("InputServer is not ready", LoggingLevel::ERR, "InputServer");
        return;
    }

    if(groups_amount==0){
        s_log.Log("InputServer has no groups", LoggingLevel::ERR, "InputServer");
        return;
    }

    for(int i=0; i<active_group.events_amount; i++){
        if(active_group.events[i].type==CheckInput(active_group.events[i])){
            active_group.events[i].callback();
        }
    }

    last_mouse_pos=io->MousePos;
}

void ACD::InputServer::SetIO(ImGuiIO *new_io)
{
    io=new_io;
    is_ready=true;
}

ImGuiIO *ACD::InputServer::GetIO()
{
    return io;
}

ImVec2 ACD::InputServer::GetMousePos()
{
    return io->MousePos;
}

ImVec2 ACD::InputServer::GetMouseDelta()
{
    return io->MouseDelta;
}

ACD::InputServer::~InputServer()
{
    if(groups!=nullptr){
        for (int i = 0; i < groups_amount; i++)
        {
            if(groups[i].events!=nullptr){
                delete [] groups[i].events;
            }
        }
        
        delete [] groups;
    }
}

ACD::InputServer ACD::InputServer::operator=(const InputServer &origin)
{
    this->io=origin.io;
    this->is_ready=origin.is_ready;
    this->last_mouse_pos=origin.last_mouse_pos;
    this->active_group=origin.active_group;
    this->groups_amount=origin.groups_amount;

    this->groups=new InputGroup[groups_amount];
    for(int i=0; i<groups_amount; i++){
        this->groups[i]=origin.groups[i];
    }

    return *this;
}
