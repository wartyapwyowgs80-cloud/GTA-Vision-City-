#include "Game/VisionCityGameMode.h"
#include "Player/VisionCityCharacter.h"

AVisionCityGameMode::AVisionCityGameMode()
{
    DefaultPawnClass = AVisionCityCharacter::StaticClass();
}
