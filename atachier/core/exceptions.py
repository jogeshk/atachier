"""Atachier exceptions."""


class AtachierError(Exception):
    """Base Atachier exception."""


class ValidationError(AtachierError, ValueError):
    """Raised when Atachier data is invalid."""
