#pragma once

#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include <DeclarationsUp.hpp>


class CodeGen {
    struct VarInfo {
        std::string ptrReg; // example "%v0"
        bool isMutable;
    };

    struct LoopLabels {
        std::string condLabel;
        std::string endLabel;
    };

    std::string grammar_;
    std::string moduleIr_;
    std::string funcAllocas_;
    std::string funcBody_;

    std::string currentLabel_;
    bool blockTerminated_ = false;
    bool hasError_ = false;

    size_t regCounter_ = 0;
    size_t varCounter_ = 0;
    size_t labelCounter_ = 0;

    // name_function -> count argumets
    std::unordered_map<std::string, size_t> functions_;
    // scopes stack
    std::vector<std::unordered_map<std::string, VarInfo>> scopes_;
    std::vector<LoopLabels> loopStack_;

    void reportError(const AstNode* node, std::string_view msg);

    std::string nextReg();
    std::string nextVarReg();
    std::string nextLabel(std::string_view hint);

    void pushScope();
    void popScope();
    const VarInfo* lookupVar(const std::string& name) const;

    void emit(std::string_view inst);
    void emitAlloca(std::string_view reg);
    void emitBrIfOpen(std::string_view target);
    void startBlock(std::string_view label);

    void collectFunctions(const Program& program);
    void genExternDecl(const ExternDecl* decl);
    void genFuncDecl(const FuncDecl* decl);
    void genTopLevelMain(const std::vector<const Statement*>& stmts, const Program& program);

    void genStmt(const Statement* stmt);
    void genBlock(const BlockStmt* block);
    void genDecl(const DeclStmt* stmt);
    void genAssign(const AssignStmt* stmt);
    void genReturn(const ReturnStmt* stmt);
    void genIf(const IfStmt* stmt);
    void genWhile(const WhileStmt* stmt);

    std::string genExpr(const Expression* expr);
    std::string genUnary(const UnaryExpr* expr);
    std::string genBinary(const BinaryExpr* expr);
    std::string genShortCircuit(const BinaryExpr* expr);
    std::string genCall(const CallExpr* expr);
    std::string toBoolI1(const std::string& i64Val);

public:
    explicit CodeGen(std::string grammar = "1");
    static std::unique_ptr<Program> loadAstFromJson(const std::string& filePath);
    std::string generate(const Program& program);
    bool hasError() const { return hasError_; }
};