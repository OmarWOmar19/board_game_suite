#ifndef GAME_SESSION
#define GAME_SESSION

#include <string>

class game_session {

    protected:
        std::string last_error;
        
    public:
        
        virtual ~game_session() = default;
        
        virtual bool setup() = 0;
        virtual bool run() = 0;
        
        std::string get_last_error() const {
            return last_error;
        };

};

#endif