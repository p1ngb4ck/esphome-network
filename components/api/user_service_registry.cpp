#include "user_service_registry.h"
#ifdef USE_API_USER_DEFINED_ACTIONS
#include "api_server.h"
#include "user_services.h"

namespace esphome::api {

UserServiceRegistry global_user_services;

void UserServiceRegistry::assign(std::initializer_list<UserServiceDescriptor *> services) {
  this->services_.assign(services);
}

void UserServiceRegistry::add(UserServiceDescriptor *descriptor) {
  this->services_.push_back(descriptor);
}

#ifdef USE_API_USER_DEFINED_ACTION_RESPONSES
void UserServiceRegistry::respond(uint32_t call_id, bool success, StringRef error_message, const uint8_t *data,
                                  size_t length) {
  if (global_api_server == nullptr)
    return;
#ifdef USE_API_USER_DEFINED_ACTION_RESPONSES_JSON
  if (data != nullptr) {
    global_api_server->send_action_response(call_id, success, error_message, data, length);
    return;
  }
#endif
  global_api_server->send_action_response(call_id, success, error_message);
}

void UserServiceRegistry::finish(uint32_t call_id) {
  if (global_api_server != nullptr)
    global_api_server->unregister_active_action_call(call_id);
}
#ifdef USE_API_USER_DEFINED_ACTION_RESPONSES_JSON
void UserServiceRegistry::respond_json_(uint32_t call_id, bool success, StringRef error_message,
                                        void (*build)(void *ctx, JsonObject root), void *ctx, bool with_data) {
  if (!with_data) {
    this->respond(call_id, success, error_message);
    return;
  }
  const auto json = json::build_json([build, ctx](JsonObject root) { build(ctx, root); });
  this->respond(call_id, success, error_message, reinterpret_cast<const uint8_t *>(json.data()), json.size());
}
#endif
#endif

}
#endif
