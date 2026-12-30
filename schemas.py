from pydantic import BaseModel, EmailStr, Field

class RegisterRequest(BaseModel):
    username: str = Field(min_length=3, max_length=24, pattern=r"^[A-Za-z0-9_]+$")
    email: EmailStr
    password: str = Field(min_length=10, max_length=128)

class LoginRequest(BaseModel):
    email: EmailStr
    password: str

class TokenResponse(BaseModel):
    access_token: str
    token_type: str = "bearer"

class PlayerResponse(BaseModel):
    username: str
    email: EmailStr

class ServerCreate(BaseModel):
    id: str = Field(min_length=3, max_length=40)
    region: str = "south-america"
    address: str
    max_players: int = Field(default=50, ge=1, le=50)
