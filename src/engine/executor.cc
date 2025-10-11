#include "src/engine/executor.h"

namespace graph_engine {

void *execute_invoke_vertex(void *args) {
  auto param =
      reinterpret_cast<::std::tuple<GraphVertex *, GraphVertexClosure> *>(args);
  auto vertex = std::get<0>(*param);
  auto &closure = std::get<1>(*param);
  vertex->run(::std::move(closure));
  delete param; // TODO：run 会抛异常而漏掉 delete 吗？
  return nullptr;
}

static void *execute_invoke_closure(void *args) {
  auto param =
      reinterpret_cast<::std::tuple<ClosureContext *, ClosureCallback *> *>(
          args);
  auto closure = std::get<0>(*param);
  auto callback = std::get<1>(*param);
  closure->run(callback);
  delete param;
  return nullptr;
}

} // namespace graph_engine