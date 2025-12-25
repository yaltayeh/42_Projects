import NextAuth from "next-auth"

declare module "next-auth" {
  interface Session {
    user: {
      student_id?: string | null
      name?: string | null
      email?: string | null
      image?: string | null
      role?: string | null
    }
  }

  interface User {
    student_id?: string | null
    role?: string | null
  }
}

declare module "next-auth/jwt" {
  interface JWT {
    role?: string | null
  }
}
