#include "plugin.hpp"
Plugin* pluginInstance;
void init(Plugin* p) {
    pluginInstance = p;
    p->addModel(modelNavigator);
    p->addModel(modelABCSequencer);
    p->addModel(modelABCVoice16);
    p->addModel(modelABCVoice8);
}
