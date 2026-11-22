#include <gtest/gtest.h>

#include "CKAll.h"

// The original registers every enum, flags and structure the same way
// (CK2.dll, CKParameterManager::RegisterNewEnum, RegisterNewFlags and
// RegisterNewStructure): enums and flags are kept as an Integer, a
// structure as one word per member, none with a class of its own. It has no
// parameter type of the Flags guid.

class CKParameterTypeRegistrationTest : public ::testing::Test {
protected:
    static void SetUpTestSuite() {
        ASSERT_EQ(CK_OK, CKStartUp());
        ASSERT_EQ(CK_OK, CKCreateContext(&context_, nullptr, 0, 0));
        ASSERT_NE(nullptr, context_);
    }

    static void TearDownTestSuite() {
        if (context_) {
            CKCloseContext(context_);
            context_ = nullptr;
        }
        CKShutdown();
    }

    static CKParameterManager *Manager() {
        return context_->GetParameterManager();
    }

    static CKContext *context_;
};

CKContext *CKParameterTypeRegistrationTest::context_ = nullptr;

TEST_F(CKParameterTypeRegistrationTest, FlagsDeriveFromInteger) {
    const CKGUID guid(0x4e4d4602, 0x00000001);
    ASSERT_EQ(CK_OK, Manager()->RegisterNewFlags(guid, "Registration Flags", "Fast=1,Loud=2"));
    CKParameterTypeDesc *desc = Manager()->GetParameterTypeDescription(guid);
    ASSERT_NE(nullptr, desc);
    EXPECT_TRUE(desc->DerivedFrom == CKPGUID_INT);
    EXPECT_EQ(4, static_cast<int>(desc->DefaultSize));
    EXPECT_EQ(static_cast<CKDWORD>(CKPARAMETERTYPE_FLAGS), desc->dwFlags);
    EXPECT_EQ(0, static_cast<int>(desc->Cid));
    EXPECT_TRUE(Manager()->IsDerivedFrom(guid, CKPGUID_INT));
}

TEST_F(CKParameterTypeRegistrationTest, EnumsDeriveFromInteger) {
    const CKGUID guid(0x4e4d4602, 0x00000002);
    ASSERT_EQ(CK_OK, Manager()->RegisterNewEnum(guid, "Registration Enum", "Slow=1,Quick=2"));
    CKParameterTypeDesc *desc = Manager()->GetParameterTypeDescription(guid);
    ASSERT_NE(nullptr, desc);
    EXPECT_TRUE(desc->DerivedFrom == CKPGUID_INT);
    EXPECT_EQ(4, static_cast<int>(desc->DefaultSize));
    EXPECT_EQ(static_cast<CKDWORD>(CKPARAMETERTYPE_ENUMS), desc->dwFlags);
    EXPECT_EQ(0, static_cast<int>(desc->Cid));
}

TEST_F(CKParameterTypeRegistrationTest, StructuresDeriveFromNothing) {
    const CKGUID guid(0x4e4d4602, 0x00000003);
    XArray<CKGUID> members;
    members.PushBack(CKPGUID_INT);
    members.PushBack(CKPGUID_FLOAT);
    ASSERT_EQ(CK_OK, Manager()->RegisterNewStructure(guid, "Registration Pair", "Count,Rate", members));
    CKParameterTypeDesc *desc = Manager()->GetParameterTypeDescription(guid);
    ASSERT_NE(nullptr, desc);
    EXPECT_TRUE(desc->DerivedFrom == CKGUID());
    EXPECT_EQ(8, static_cast<int>(desc->DefaultSize));
    EXPECT_EQ(static_cast<CKDWORD>(CKPARAMETERTYPE_STRUCT), desc->dwFlags);
    EXPECT_EQ(0, static_cast<int>(desc->Cid));
}

TEST_F(CKParameterTypeRegistrationTest, HasNoFlagsType) {
    EXPECT_LT(Manager()->ParameterGuidToType(CKPGUID_FLAGS), 0);
}
