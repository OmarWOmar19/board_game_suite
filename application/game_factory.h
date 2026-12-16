#ifndef GAME_FACTORY
#define GAME_FACTORY

#include <memory>

#include "game_type.h"
#include "game_session.h"

class game_factory {

    public:
        static std::unique_ptr<game_session> create_session(game_type type);

};

#endif