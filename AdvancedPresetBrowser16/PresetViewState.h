#pragma once
#include <optional>

// A visibility change is not a preset change. Keep navigation independent
// from the host Choice pin, including redundant asynchronous notifications.
class PresetViewState {
 std::optional<int> lastChoice;
 bool pending=true, initial=true;
public:
 void observeChoice(int id) {
  if(!lastChoice || *lastChoice!=id){lastChoice=id;pending=true;}
 }
 void localChoice(int id) {lastChoice=id;pending=false;initial=false;}
 void manualNavigation() {pending=false;initial=false;}
 bool needsReveal() const {return pending;}
 bool initialReveal() const {return initial;}
 void resolved() {pending=false;initial=false;}
};
