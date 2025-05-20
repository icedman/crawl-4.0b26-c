#ifndef ENTITY_CUSTOM_H
#define ENTITY_CUSTOM_H

#define ENTITY_TYPES(TYPE) \
  TYPE(ENTITY_TYPE_OTHER, other)

// All entity types share the same struct. Calling ENTITY_DEFINE() defines that
// struct with the fields required by high_impact and the additional fields
// specified here.

ENTITY_DEFINE(
    // Entity private data
    union {
      struct {
        bool flip;
      } player;
    };)

// The entity_message_t is used with the entity_message() function. You can
// extend this as you wish.

typedef enum {
  EM_INVALID,
  EM_ACTIVATE,
} entity_message_t;

#endif // ENTITY_CUSTOM_H
