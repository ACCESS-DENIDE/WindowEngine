#include "InputServer.hpp"

ACD::InputType ACD::InputServer::CheckInput(InputEvent &event)
{
    return InputType();
}

ACD::InputServer::InputServer()
{
    io=nullptr;
    is_ready=false;
    groups.clear();
    active_group=nullptr;
}

ACD::InputServer::InputServer(ImGuiIO *new_io)
{
    io=new_io;
    is_ready=true;
    groups.clear();
    active_group=nullptr;
}

ACD::InputServer::InputServer(const InputServer &origin)
{
    this->io=origin.io;
    this->is_ready=origin.is_ready;
    this->active_group=origin.active_group;

    

    for(std::map<std::string, InputGroup>::const_iterator it = origin.groups.begin(); it!=origin.groups.end(); it++){
        InputGroup temp;
        InputGroup source=it->second;
        temp.events_amount=source.events_amount;
        temp.id=source.id;
        temp.events=new InputEvent[temp.events_amount];

        for(int i =0; i<temp.events_amount; i++){
            temp.events[i]=source.events[i];
        }

        this->groups.insert(std::pair<std::string, InputGroup> (it->first, temp));
    }

}

void ACD::InputServer::PollInputs()
{
    if(is_ready==false){
        s_log.Log("InputServer is not ready", LoggingLevel::ERR, "InputServer");
        return;
    }

    if(groups.size()==0){
        s_log.Log("InputServer has no groups", LoggingLevel::ERR, "InputServer");
        return;
    }

    for(int i=0; i<active_group->events_amount; i++){
        if(active_group->events[i].type==CheckInput(active_group->events[i])){
            active_group->events[i].callback();
        }
    }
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
    for(std::map<std::string, InputGroup>::const_iterator it = groups.begin(); it!=groups.end(); it++){
        
        delete [] it->second.events;

    }
}

ACD::InputServer ACD::InputServer::operator=(const InputServer &origin)
{
    this->io=origin.io;
    this->is_ready=origin.is_ready;
    this->active_group=origin.active_group;

    

    for(std::map<std::string, InputGroup>::const_iterator it = origin.groups.begin(); it!=origin.groups.end(); it++){
        InputGroup temp;
        InputGroup source=it->second;
        temp.events_amount=source.events_amount;
        temp.id=source.id;
        temp.events=new InputEvent[temp.events_amount];

        for(int i =0; i<temp.events_amount; i++){
            temp.events[i]=source.events[i];
        }

        this->groups.insert(std::pair<std::string, InputGroup> (it->first, temp));
    }

    return *this;
}