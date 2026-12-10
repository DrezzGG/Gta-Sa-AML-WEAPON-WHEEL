#include <mod/amlmod.h>
#include <mod/logger.h>

MYMOD(net.drezz.weaponwheel, Dzz Weapon Wheel, 0.1, DrezzGG)

ON_MOD_LOAD()
{
    logger->SetTag("DzzWheel");
    logger->Info("Dzz Weapon Wheel plugin loaded!");
}
