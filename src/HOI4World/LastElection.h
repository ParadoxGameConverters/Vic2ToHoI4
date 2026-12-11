#ifndef HOI4_LAST_ELECTION_H
#define HOI4_LAST_ELECTION_H



#include "external/common_items/Date.h"



namespace HoI4
{

// HoI4 holds an election as soon as a full term has passed since the last one, so a date from long before the start
// would put an election on the first day. This moves the date by whole terms into the term that ends at HoI4's start
// and keeps its day and month.
[[nodiscard]] date convertLastElection(const date& vic2LastElection);

} // namespace HoI4



#endif // HOI4_LAST_ELECTION_H
