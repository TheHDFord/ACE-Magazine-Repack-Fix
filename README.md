# ACE Magazine Repack Fix
Unofficial fix for the Arma Reforger mod [ACE Magazine Repack](https://reforger.armaplatform.com/workshop/611CB1D409001EB0) (required). Not made by or affiliated with the ACE team.
Workshop: https://reforger.armaplatform.com/workshop/6BD4A17D51B2F86C

![Without the fix 80 rounds are lost](docs/preview.jpg)

ACE Magazine Repack 1.4.3 works out what stays in the first magazine as `(from + to) % capacity of the target`. That is only right when both magazines have the same capacity. This mod overrides `ACE_MagRepack_Repack` for the case where not everything fits: the target is filled and the rest stays where it was.

| Dragged onto | Without the fix | With the fix |
|---|---|---|
| 100-round drum (100) onto a 20-round magazine (0) | drum deleted, 80 rounds lost | 80 + 20 |
| 100-round drum (100) onto a 20-round magazine (10) | 10 + 20, 80 rounds lost | 90 + 20 |
| 100-round drum (50) onto a 20-round magazine (0) | 10 + 20, 20 rounds lost | 30 + 20 |

## Do you need it?
The base game repacks magazines itself since version 1.6, round by round and without this problem. The ACE team has therefore removed the old repacking from their development version ([pull request #532](https://github.com/acemod/ACE-Anvil/pull/532)). This fix is only for servers that run the workshop release 1.4.3 and want its instant repacking.

## Licence
[Arma Public License (APL)](https://www.bohemia.net/community/licenses/arma-public-license)
