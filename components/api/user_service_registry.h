#pragma once

#include "esphome/core/defines.h"
#ifdef USE_API_USER_DEFINED_ACTIONS
#include <initializer_list>
#include <memory>
#include <type_traits>
#include <vector>

#include "esphome/core/component.h"
#include "esphome/core/string_ref.h"
#ifdef USE_API_USER_DEFINED_ACTION_RESPONSES_JSON
#include "esphome/components/json/json_util.h"
#endif

namespace esphome::api {

class UserServiceDescriptor;

class UserServiceRegistry
{
 public:
  void assign(std::initializer_list<UserServiceDescriptor *> services);
  void add(UserServiceDescriptor *descriptor);
  const std::vector<UserServiceDescriptor *> &services() const { return this->services_; }

#ifdef USE_API_USER_DEFINED_ACTION_RESPONSES
  void respond(uint32_t call_id, bool success, StringRef error_message, const uint8_t *data = nullptr,
               size_t length = 0);
  void finish(uint32_t call_id);
#ifdef USE_API_USER_DEFINED_ACTION_RESPONSES_JSON
  template<typename F>
  void respond_json(uint32_t call_id, bool success, StringRef error_message, F &&build, bool with_data = true) {
    this->respond_json_(
        call_id, success, error_message,
        [](void *ctx, JsonObject root) { (*static_cast<std::remove_reference_t<F> *>(ctx))(root); },
        const_cast<void *>(static_cast<const void *>(std::addressof(build))), with_data);
  }
#endif
#endif

 protected:
#ifdef USE_API_USER_DEFINED_ACTION_RESPONSES_JSON
  void respond_json_(uint32_t call_id, bool success, StringRef error_message, void (*build)(void *ctx, JsonObject root),
                     void *ctx, bool with_data);
#endif
  std::vector<UserServiceDescriptor *> services_;
};

extern UserServiceRegistry global_user_services;

}
#endif
