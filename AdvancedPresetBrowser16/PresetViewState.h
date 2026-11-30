#pragma once
#include <optional>
#include <string>

// Visibility and repeated identical notifications must not reset navigation.
// List indices can be reused by the host, including restored session presets.
class PresetViewState {
 std::optional<int> lastChoice;
 std::optional<std::wstring> identity;
 bool identityObserved=false, pending=true, initial=true;
public:
 void observeChoice(int id) {
  if(!lastChoice || *lastChoice!=id){lastChoice=id;pending=true;identity.reset();identityObserved=false;}
 }
 void observeIdentity(const std::optional<std::wstring>& next){
  if(identityObserved&&identity!=next)pending=true;
  identity=next;identityObserved=true;
 }
 void localChoice(int id) {lastChoice=id;identity.reset();identityObserved=false;pending=false;initial=false;}
 void manualNavigation() {pending=false;initial=false;}
 bool needsReveal() const {return pending;}
 bool initialReveal() const {return initial;}
 void resolved() {pending=false;initial=false;}
};
