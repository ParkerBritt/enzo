#include "Engine/Parameter/NodeParameter.h"
#include "Engine/Expression/ExpressionContext.h"
#include "Engine/Network/NetworkManager.h"
#include <memory>

namespace enzo {

prm::NodeParameter::NodeParameter(Template prmTemplate, nt::NodeId nodeId)
    : Parameter{std::move(prmTemplate)}, nodeId_{nodeId}
{
}

std::unique_ptr<expr::ExpressionContext> prm::NodeParameter::makeExpressionContext_() const
{
    return std::make_unique<expr::ExpressionContext>(nodeId_);
}

} // namespace enzo
