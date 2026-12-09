#ifndef _DANDELION_META_FUNCTION_H
#define _DANDELION_META_FUNCTION_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>

#include "io_buffer.h"

/*
    Helpers for writing the planner of a metafunction.

    A metafunction is applied in a composition as
        plan (info = x) (a, b, c) => (d);
    Its planner gets the planner params (`info`) as the first input sets, as
    for any other function, and in addition:
    - the input set DANDELION_META_INPUT_METADATA_SET, describing the data
      inputs (`a, b, c`)
    - the input set DANDELION_META_OUTPUT_METADATA_SET, naming the outputs
      (`d`)
    It returns the source of a composition in the output set
    DANDELION_META_COMPOSITION_SET.
    That composition is run on the data inputs and produces the outputs, both
    matched by position: its first input set gets `a`, its first output set
    becomes `d` and so on.

    The planner can also pass data of its own to the composition, in any
    number of plan input sets it creates while running (see
    dandelion_meta_add_plan_input_set). They are input sets of the
    composition after the data inputs, in the order they were created: for
    the application above, the composition gets the first plan input set as
    its fourth input set. Its number of input sets is the number of data
    inputs plus the number of plan input sets.
*/

#define DANDELION_META_INPUT_METADATA_SET "__dandelion_metadata_in"
#define DANDELION_META_OUTPUT_METADATA_SET "__dandelion_metadata_out"
#define DANDELION_META_COMPOSITION_SET "composition"
// Output set holding the items of all plan input sets. The platform splits it
// into the plan input sets by the index the functions below prefix the item
// idents with (`<index>:<ident>`), and strips the prefix again.
#define DANDELION_META_PLAN_INPUTS_SET "plan_inputs"
#define DANDELION_META_PLAN_INPUT_INDEX_SEPARATOR ':'

// Returned for a plan input set that could not be created
#define DANDELION_META_INVALID_SET ((size_t)-1)

// Description of a data input of the metafunction application
typedef struct DandelionMetaInput {
  // Name of the set in the composition applying the metafunction
  // (not necessarily null-terminated)
  const char *ident;
  size_t ident_len;
  // Number of items in the set
  size_t num_items;
  // Summed size in bytes of the items whose size is known
  size_t known_size;
  // Number of items whose size is not known yet (IO items that are only
  // fetched when the plan runs). They are not part of known_size.
  size_t num_unknown_size;
  // Sum of the logical sizes of the items (see IoBuffer::logical_size),
  // saturating at UINT64_MAX. Items that were not given one, such as IO items,
  // count as 0.
  uint64_t logical_size;
} DandelionMetaInput;

// Description of an output of the metafunction application
typedef struct DandelionMetaOutput {
  // Name of the set in the composition applying the metafunction
  // (not necessarily null-terminated)
  const char *ident;
  size_t ident_len;
} DandelionMetaOutput;

// Number of data inputs of the application, 0 if the function is no planner
size_t dandelion_meta_input_count(void);
// Fills in the description of the data input at position idx.
// Returns 0 on success, -1 if there is no such input or it is malformed.
int dandelion_meta_get_input(size_t idx, DandelionMetaInput *input);

// Number of outputs of the application, 0 if the function is no planner
size_t dandelion_meta_output_count(void);
// Fills in the description of the output at position idx.
// Returns 0 on success, -1 if there is no such output.
int dandelion_meta_get_output(size_t idx, DandelionMetaOutput *output);

// Sets the composition to run in place of the metafunction, given as source
// with as many input sets as the application has data inputs plus the number
// of plan input sets, and as many output sets as the application has. The
// source is copied, so it does not need to outlive the call. Can only be set
// once. Returns 0 on success, -1 if the function is no planner, the plan was
// already set or there is not enough memory.
int dandelion_meta_set_plan(const char *composition, size_t composition_len);

// Creates a new, empty plan input set and returns its index among the plan
// input sets, starting at 0. The composition gets it as input set at position
// dandelion_meta_input_count() + index. Returns DANDELION_META_INVALID_SET if
// the function is no planner.
size_t dandelion_meta_add_plan_input_set(void);

// Number of plan input sets created so far.
size_t dandelion_meta_plan_input_set_count(void);

// Adds an item to the plan input set at set_idx, the composition gets it with
// the same ident, key and data. As for dandelion_add_output, the data is not
// copied and needs to stay valid until the function exits. The ident is
// copied. Returns 0 on success, -1 if there is no such plan input set or there
// is not enough memory.
int dandelion_meta_add_plan_input(size_t set_idx, IoBuffer item);

#ifdef __cplusplus
}
#endif

#endif
